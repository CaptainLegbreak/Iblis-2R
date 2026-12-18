// When the flag at 0x143559C88 is set, calls the hook at +0x28 of the table at 0x142886808 with the argument and
// iblis: std:c++17
// clears the flag.

struct sub_00000001411D79A0_Hooks
{
    void* pfUnknown[5];                                                  // +0x00
    void (*pfHook)(void* pArg);                                          // +0x28
};

extern bool g_0000000143559C88;   // 0x0000000143559C88
extern sub_00000001411D79A0_Hooks* g_0000000142886808;   // 0x0000000142886808
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x00000001411D79A0
void sub_00000001411D79A0(void* pArg)
{
    if (g_0000000143559C88)
    {
        g_0000000142886808->pfHook(pArg);
        g_0000000143559C88 = false;
    }
}
