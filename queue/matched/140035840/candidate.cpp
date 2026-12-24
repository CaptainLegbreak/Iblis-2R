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

extern String_1400357E0 g_0000000141955D50;   // 0x0000000141955D50
void __cdecl sub_0000000141526020();   // 0x0000000141526020

// 0x0000000140035840
int sub_0000000140035840()
{
    (&g_0000000141955D50)->reserve(19);
    memcpy(g_0000000141955D50.pData, "data/hd/env/preset/", 19);
    g_0000000141955D50.pData[19] = '\0';
    g_0000000141955D50.nSize = 19;
    return atexit(sub_0000000141526020);
}
