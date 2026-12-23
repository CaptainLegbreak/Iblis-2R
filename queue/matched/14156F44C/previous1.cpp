// 0x000000014156F44C - abort trap on a helper result
void* sub_000000014156F444();   // 0x000000014156F444
typedef void (*FnPtr_14156F44C)();
extern FnPtr_14156F44C sub_00000001415DD268;   // 0x00000001415DD268
extern "C" [[noreturn]] void __cdecl abort(void);   // 0x000000014157AA18

// 0x000000014156F44C
void sub_000000014156F44C()
{
    if (sub_000000014156F444())
        sub_00000001415DD268();
    abort();
    (void)0;
}
