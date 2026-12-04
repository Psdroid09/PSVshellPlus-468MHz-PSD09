"""Verify Vita FSELF module identities and Shell-to-kernel import compatibility."""
from pathlib import Path
import struct
import sys
import zlib


def parse_module(path, name):
    data = path.read_bytes()
    if data[:4] != b"SCE\0":
        raise ValueError(f"{path.name}: missing FSELF header")
    eh, ph, _, si = struct.unpack_from("<QQQQ", data, 0x40)
    if data[eh:eh + 6] != b"\x7fELF\x01\x01":
        raise ValueError(f"{path.name}: not an ELF32 little-endian image")
    machine = struct.unpack_from("<H", data, eh + 18)[0]
    if machine != 40:
        raise ValueError(f"{path.name}: not ARM")
    entry = struct.unpack_from("<I", data, eh + 24)[0]
    index, mo = entry >> 30, entry & 0x3fffffff
    _, _, base, _, expected, *_ = struct.unpack_from("<8I", data, ph + index * 32)
    start, length, compression, _ = struct.unpack_from("<4Q", data, si + index * 32)
    segment = data[start:start + length]
    if compression == 2:
        segment = zlib.decompress(segment)
    if len(segment) != expected or segment[mo + 4:mo + 31].split(b"\0", 1)[0] != name:
        raise ValueError(f"{path.name}: invalid segment or module name")
    return segment, base, mo


def word(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


root = Path(sys.argv[1])
k, kb, km = parse_module(root / "PSVshellPlus_Kernel.skprx", b"PSVshellPlus_Kernel")
s, sb, sm = parse_module(root / "PSVshellPlus_Shell.suprx", b"PSVshellPlus_Shell")
lib = 0x0366B343
exported, imported = set(), set()
for off in range(word(k, km + 0x24), word(k, km + 0x28), 0x20):
    if word(k, off + 0x10) == lib:
        count = struct.unpack_from("<H", k, off + 6)[0]
        table = word(k, off + 0x18) - kb
        exported = {word(k, table + 4 * i) for i in range(count)}
start, end = word(s, sm + 0x2c), word(s, sm + 0x30)
for off in range(start, end, 0x34):
    if word(s, off + 0x10) == lib:
        count = struct.unpack_from("<H", s, off + 6)[0]
        table = word(s, off + 0x1c) - sb
        imported = {word(s, table + 4 * i) for i in range(count)}
if len(exported) != 15 or not imported or not imported <= exported or 0x698905ff not in imported:
    raise SystemExit(f"Kernel/Shell imports do not match: {len(exported)} exports, {len(imported)} imports")
resource = (root / "psvshell_plugin.rco").read_bytes()
if len(resource) < 1024 or resource[:4] != b"RCOF":
    raise SystemExit("Invalid or truncated quick-menu resource")
print(f"PASS: ARM FSELF pair, {len(imported)} Shell imports covered by {len(exported)} kernel exports")
