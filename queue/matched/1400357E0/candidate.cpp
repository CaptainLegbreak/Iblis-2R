extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

extern String_1400357E0 g_0000000141955F10;   // 0x0000000141955F10
void __cdecl sub_0000000141525FD0();   // 0x0000000141525FD0

// 0x00000001400357E0
int sub_00000001400357E0()
{
    (&g_0000000141955F10)->reserve(20);
    memcpy(g_0000000141955F10.pData, "data/hd/env/cluster/", 20);
    g_0000000141955F10.pData[20] = '\0';
    g_0000000141955F10.nSize = 20;
    return atexit(sub_0000000141525FD0);
}
