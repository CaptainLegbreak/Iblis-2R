extern "C" int __cdecl strcmp(const char* szLeft, const char* szRight);
#pragma intrinsic(strcmp)

struct Names_1409F4630
{
    char pad0x00[0x28];
    const char* (*pfnGetName)(unsigned short nId);   // 0x28
    unsigned short* pIds;                   // 0x30
};

struct Object_1409F4630
{
    char pad0x000[0x368];
    const char** ppNames;                   // 0x368
    unsigned int nNames;                    // 0x370
    char pad0x374[0x1C];
    Names_1409F4630* pNames;                // 0x390
};

// Returns the position of slot nSlot's name in the object's name list, or -1.
// 0x00000001409F4630
int sub_00000001409F4630(Object_1409F4630* pThis, int nSlot)
{
    if ((unsigned int)nSlot > 0xFF)
        return -1;

    Names_1409F4630* pNames = pThis->pNames;
    unsigned short nId = pNames->pIds[nSlot];
    const char* szName = pNames->pfnGetName(nId);
    for (unsigned int i = 0; i < pThis->nNames; ++i)
    {
        const char* szEntry = pThis->ppNames[i];
        if (szEntry && szEntry[0] == szName[0] && !strcmp(szEntry, szName))
            return i;
    }
    return -1;
}
