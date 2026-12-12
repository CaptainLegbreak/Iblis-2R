typedef void (*PFN)();
PFN sub_000000014156F444();   // 0x000000014156F444
[[noreturn]] void sub_000000014157AA18();   // 0x000000014157AA18

// 0x000000014156F44C
[[noreturn]] void sub_000000014156F44C()
{
    PFN pfn = sub_000000014156F444();
    if (pfn)
        pfn();
    sub_000000014157AA18();
}
