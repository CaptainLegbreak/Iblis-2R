extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)(void));
void sub_00000001415B9920();   // 0x00000001415B9920

struct Holder1400662E0
{
    void* pValue;
};

extern void* g_0000000142067AE0;   // 0x0000000142067AE0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Initializer1400662E0
{
    Initializer1400662E0()
    {
        (*(Holder1400662E0*)&g_0000000142067AE0).pValue = 0;
        atexit(sub_00000001415B9920);
    }
};

// Makes the shared holder empty on first use, then sleeps for a millisecond.
// 0x00000001400662E0
void sub_00000001400662E0()
{
    static Initializer1400662E0 s_Init;
    Sleep(1);
}
