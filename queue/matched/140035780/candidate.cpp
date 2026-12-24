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

extern String_1400357E0 g_0000000141955FF0;   // 0x0000000141955FF0
void __cdecl sub_0000000141525F80();   // 0x0000000141525F80

// Sets up the global tiles path string and registers its cleanup.
// 0x0000000140035780
int sub_0000000140035780()
{
    (&g_0000000141955FF0)->reserve(18);
    memcpy(g_0000000141955FF0.pData, "data/global/tiles/", 18);
    g_0000000141955FF0.pData[18] = '\0';
    g_0000000141955FF0.nSize = 18;
    return atexit(sub_0000000141525F80);
}
