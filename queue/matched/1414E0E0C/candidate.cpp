// The runtime's handler for a call through a pure virtual slot. It is built with control flow guard: the handler is
// called through the guard's dispatch pointer.
void* sub_00000001414E0E04();   // 0x00000001414E0E04
typedef void (*FnPtr_1414E0E0C)();
extern FnPtr_1414E0E0C sub_000000014154F230;   // 0x000000014154F230
extern "C" [[noreturn]] void __cdecl abort(void);   // 0x00000001414E816C

// 0x00000001414E0E0C
extern "C" int __cdecl _purecall()
{
    if (sub_00000001414E0E04())
        sub_000000014154F230();
    abort();
}
