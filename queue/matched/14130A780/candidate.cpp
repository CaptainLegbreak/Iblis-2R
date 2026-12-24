void* sub_000000014130A8F0();   // 0x000000014130A8F0
[[noreturn]] void sub_000000014129E870();   // 0x000000014129E870

typedef void (*TerminateHandler_14130A780)();

// 0x000000014130A780
[[noreturn]] void sub_000000014130A780()
{
    ((TerminateHandler_14130A780)sub_000000014130A8F0())();
    sub_000000014129E870();
}
