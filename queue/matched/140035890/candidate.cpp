extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

extern String_140035890 g_0000000141A45110;   // 0x0000000141A45110
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0
void __cdecl sub_00000001415B4750();   // 0x00000001415B4750

// 0x0000000140035890
int sub_0000000140035890()
{
    sub_000000014005CEC0(&g_0000000141A45110, 20);
    memcpy(g_0000000141A45110.pData, "data/hd/env/cluster/", 20);
    g_0000000141A45110.pData[20] = '\0';
    g_0000000141A45110.nSize = 20;
    return atexit(sub_00000001415B4750);
}
