#!/usr/bin/env python3
"""Compile the production quick-menu ownership methods with mock PAF widgets."""
import os
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
shell = root / 'PSVshellPlus_Shell'
menu = (shell / 'impose.cpp').read_text()
hud = (shell / 'hud.cpp').read_text()


def method(text, marker):
    start = text.index(marker)
    return text[start:text.index('\n\t}', start) + 3]


mock = r'''
#include <cassert>
#include <cstddef>
#include <cstdint>

struct Plugin {};
namespace ui {
struct Widget {
    unsigned hash;
    Widget *child;
    Widget *FindChild(unsigned key, int = 0) {
        return child && child->hash == key ? child : nullptr;
    }
    const Widget &GetName() const { return *this; }
    unsigned GetIDHash() const { return hash; }
};
using Box = Widget;
}

static ui::Widget parent{0, nullptr};
static ui::Widget *g_imposeRoot = &parent;
static int created, retired, pmonStops;
struct Impose;
static Impose *s_activeImpose = nullptr;

namespace common {
struct MainThreadCallList {
    static void Unregister(void (*)(void *), void *arg) {
        assert(arg == nullptr || arg != &parent);
        ++retired;
    }
};
}

struct Impose {
    enum { psvs_text_impose_cpu_value = 42 };
    ui::Widget label{psvs_text_impose_cpu_value, nullptr};
    ui::Widget *root;
    Impose(Plugin *, ui::Box *box) : root(box) { root->child = &label; ++created; }
    ~Impose();
    static void Attach(Plugin *, ui::Box *);
    static Impose *GetActiveForWidget(ui::Widget *);
    static void Update(void *) {}
};

static int sceCodecEnginePmonStop() { return ++pmonStops; }
struct HudDev {
    bool vnzRunning;
    ~HudDev();
    static void Update(void *) {}
};
'''

main = r'''
int main() {
    Plugin plugin;
    ui::Box first{0x0EE0C8AF, nullptr}, next{0x0EE0C8AF, nullptr};
    parent.child = &first;
    Impose::Attach(&plugin, &first);
    for (int i = 0; i < 20; ++i) Impose::Attach(&plugin, &first);
    assert(created == 1 && retired == 0);
    assert(Impose::GetActiveForWidget(first.child) == s_activeImpose);
    ui::Widget stale{Impose::psvs_text_impose_cpu_value, nullptr};
    parent.child = &next;
    assert(!Impose::GetActiveForWidget(&stale));
    Impose::Attach(&plugin, &next);
    assert(created == 2 && retired == 1);
    assert(!Impose::GetActiveForWidget(&stale));
    assert(Impose::GetActiveForWidget(next.child) == s_activeImpose);
    delete s_activeImpose;
    assert(!s_activeImpose && created == retired);
    { HudDev idle{false}; }
    assert(pmonStops == 0);
    { HudDev running{true}; }
    assert(pmonStops == 1);
}
'''

parts = [method(menu, token) for token in (
    'Impose *Impose::GetActiveForWidget',
    'void Impose::Attach',
    'Impose::~Impose',
)]
parts.append(method(hud, 'HudDev::~HudDev'))

with tempfile.TemporaryDirectory() as work:
    src = Path(work) / 'lifecycle.cpp'
    exe = src.with_suffix('')
    src.write_text('\n'.join((mock, *parts, main)))
    subprocess.run([os.getenv('CXX', 'c++'), '-std=c++11', '-Wall', '-Wextra',
                    '-Werror', '-fsanitize=undefined', str(src), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print('PASS: one quick-menu controller per view, stale events ignored, Dev monitor stopped')
