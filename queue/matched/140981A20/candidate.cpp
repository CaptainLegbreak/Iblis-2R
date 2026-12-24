
#include <cstring>

struct Names_140981A20
{
    char pad0x00[0x28];
    const char* (*pfnGetName)(unsigned short nId);   // 0x28
    unsigned short* pIds;                   // 0x30
};

struct Object_140981A20
{
    char pad0x000[0x368];
    const char** ppNames;                   // 0x368
    unsigned int nNames;                    // 0x370
    char pad0x374[0x1C];
    Names_140981A20* pNames;                // 0x390
};

// Returns the position of slot nSlot's name in the object's name list, or -1.
// 0x0000000140981A20
int sub_0000000140981A20(Object_140981A20* pThis, int nSlot)
{
    if ((unsigned int)nSlot > 0xFF)
        return -1;

    Names_140981A20* pNames = pThis->pNames;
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
