extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Unk14099B230Buffer
{
    int* pData;                             // 0x00
    int* pAlt;                              // 0x08
};

struct Unk14099B230
{
    char unk0x00[0x08];
    Unk14099B230Buffer* pSource;            // 0x08
};

// 0x000000014099B230
void sub_000000014099B230(Unk14099B230* pThis, Unk14099B230Buffer** ppDest, const unsigned int* pStart, const unsigned int* pCount)
{
    memcpy((*ppDest)->pAlt, pThis->pSource->pData + *pStart, (unsigned long long)*pCount * sizeof(int));
}
