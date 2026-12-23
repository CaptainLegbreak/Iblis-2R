struct Text_00000001400457E0
{
    const char* szText;
    unsigned long long nLength;
};

struct Object_00000001400457E0
{
    const void* pVtable;
};

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_0000000140B23280(Object_00000001400457E0* pObject, Text_00000001400457E0* pName, int nA, int nB, void* pExtra);   // 0x0000000140B23280
void sub_00000001415BE2F0();   // 0x00000001415BE2F0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_0000000141776A20[];   // 0x0000000141776A20
extern Object_00000001400457E0 g_0000000141E53760;   // 0x0000000141E53760

// 0x00000001400457E0
void sub_00000001400457E0()
{
    {
        Text_00000001400457E0 tName = { g_00000001415F6C40, 0 };
        sub_0000000140B23280(&g_0000000141E53760, &tName, 0, 0, nullptr);
    }
    g_0000000141E53760.pVtable = g_0000000141776A20;
    atexit(sub_00000001415BE2F0);
}
