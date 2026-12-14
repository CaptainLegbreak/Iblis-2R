extern "C" int __cdecl strcmp(const char*, const char*);
#pragma intrinsic(strcmp)
struct Table_1409F4330
{
    char aUnk00[0x18];
    unsigned short* pCodes;
    const char* (*pfnGetName)(unsigned short nCode);
    unsigned int nCount;
    char aUnk2C[4];
    const char** ppNames;
};
// 0x00000001409F4330
unsigned int sub_00000001409F4330(Table_1409F4330* pTable, unsigned int nId)
{
    if (nId >= 0x100)
        return 0;
    const char* szName = pTable->pfnGetName(pTable->pCodes[nId]);
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        const char* szEntry = pTable->ppNames[i];
        if (szEntry && *szEntry == *szName && !strcmp(szEntry, szName))
            return i;
    }
    return 0;
}
