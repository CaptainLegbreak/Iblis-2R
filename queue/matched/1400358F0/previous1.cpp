extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

extern String_140035890 g_0000000141A44F50;   // 0x0000000141A44F50
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0
void __cdecl sub_00000001415B47A0();   // 0x00000001415B47A0

// 0x00000001400358F0
int sub_00000001400358F0()
{
    sub_000000014005CEC0(&g_0000000141A44F50, 19);
    memcpy(g_0000000141A44F50.pData, "data/hd/env/preset/", 19);
    g_0000000141A44F50.pData[19] = '\0';
    g_0000000141A44F50.nSize = 19;
    return atexit(sub_00000001415B47A0);
}
