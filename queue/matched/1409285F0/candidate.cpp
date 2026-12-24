
#include <cstring>

struct Unk14099B230Buffer
{
    int* pData;                             // 0x00
    int* pAlt;                              // 0x08
};

struct Unk1409285F0
{
    char unk0x00[0x08];
    Unk14099B230Buffer* pSource;            // 0x08
};

// 0x00000001409285F0
void sub_00000001409285F0(Unk1409285F0* pThis, Unk14099B230Buffer** ppDest, const unsigned int* pStart, const unsigned int* pCount)
{
    memcpy((*ppDest)->pAlt, pThis->pSource->pData + *pStart, (unsigned long long)*pCount * sizeof(int));
}
