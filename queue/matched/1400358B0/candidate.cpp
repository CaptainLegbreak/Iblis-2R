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

extern String_1400357E0 g_0000000141955E30;   // 0x0000000141955E30
void __cdecl sub_0000000141526070();   // 0x0000000141526070

// 0x00000001400358B0
int sub_00000001400358B0()
{
    (&g_0000000141955E30)->reserve(51);
    memcpy(g_0000000141955E30.pData, "data/hd/env/model/global/terrain/outdoor_lod0.model", 51);
    g_0000000141955E30.pData[51] = '\0';
    g_0000000141955E30.nSize = 51;
    return atexit(sub_0000000141526070);
}
