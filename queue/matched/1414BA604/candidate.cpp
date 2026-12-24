typedef void (*PFN_sub_00000001414F81D0)();
extern PFN_sub_00000001414F81D0 LeaveCriticalSection;   // 0x000000014154E858

// Calls the function in the global pointer at 0x000000014154E858 with the caller's arguments.
// 0x00000001414BA604
void sub_00000001414BA604()
{
    LeaveCriticalSection();
}
