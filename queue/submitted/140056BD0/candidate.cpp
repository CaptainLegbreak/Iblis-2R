// A dynamic initializer: seeds a global state block from the saved value, clears the rest, and registers its destructor.
// It stands for the compiler-made initializer of that global.
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D84F0();   // 0x00000001415D84F0

extern int g_0000000141E2A0CC;   // 0x0000000141E2A0CC

struct sub_0000000140056BD0_Pair
{
    void* pFirst;
    void* pSecond;
};

extern int g_0000000141EBB630;   // 0x0000000141EBB630
extern sub_0000000140056BD0_Pair g_0000000141EBB640;   // 0x0000000141EBB640
extern sub_0000000140056BD0_Pair g_0000000141EBB650;   // 0x0000000141EBB650
extern sub_0000000140056BD0_Pair g_0000000141EBB660;   // 0x0000000141EBB660
extern int g_0000000141EBB670;   // 0x0000000141EBB670
extern int g_0000000141EBB6C0;   // 0x0000000141EBB6C0

// 0x0000000140056BD0
void sub_0000000140056BD0()
{
    g_0000000141EBB630 = g_0000000141E2A0CC;
    g_0000000141EBB670 = 0;
    g_0000000141EBB6C0 = 0;
    g_0000000141EBB640 = {};
    g_0000000141EBB650 = {};
    g_0000000141EBB660 = {};
    atexit(sub_00000001415D84F0);
}
