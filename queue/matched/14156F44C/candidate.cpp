// The runtime's handler for a call through a pure virtual slot. It is built with control flow guard: the handler is
// called through the guard's dispatch pointer.
void* sub_000000014156F444();   // 0x000000014156F444
typedef void (*FnPtr_14156F44C)();
extern FnPtr_14156F44C sub_00000001415DD268;   // 0x00000001415DD268
extern "C" [[noreturn]] void __cdecl abort(void);   // 0x000000014157AA18

// 0x000000014156F44C
extern "C" int __cdecl _purecall()
{
    if (sub_000000014156F444())
        sub_00000001415DD268();
    abort();
}
