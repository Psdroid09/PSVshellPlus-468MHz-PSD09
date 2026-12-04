// A pure-virtual call is a fatal programming error; never branch through a null weak symbol.
extern "C" __attribute__((noreturn)) void __cxa_pure_virtual()
{
	__builtin_trap();
}
