// 0x00000001409F43B0  steps a 256-entry id table past *pIndex, looking up each id's name and
// returning the position of the first name found in the object's name list.

extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)

typedef const char* (*GetNameFn_1409F43B0)(unsigned short nId);

struct NameSet_1409F43B0
{
    char pad0x00[0x18];
    unsigned short* pIds;               // 0x18
    GetNameFn_1409F43B0 pfnGetName;     // 0x20
    unsigned int nNames;                // 0x28
    const char** ppNames;               // 0x30
};

inline unsigned int FindName_1409F43B0(NameSet_1409F43B0* pSet, unsigned short nId)
{
    unsigned int nResult = 0;
    const char* szName = pSet->pfnGetName(nId);
    for (unsigned int i = 0; i < pSet->nNames; ++i)
    {
        const char* szEntry = pSet->ppNames[i];
        if (szEntry && *szEntry == *szName && strcmp(szEntry, szName) == 0)
        {
            nResult = i;
            break;
        }
    }
    return nResult;
}

// 0x00000001409F43B0
unsigned int sub_00000001409F43B0(NameSet_1409F43B0* pSet, unsigned int* pIndex)
{
    unsigned int nFound = 0;
    for (unsigned int i = *pIndex + 1; i < 0x100; ++i)
    {
        nFound = FindName_1409F43B0(pSet, pSet->pIds[i]);
        if (nFound != 0)
        {
            *pIndex = i;
            goto done;
        }
    }
    *pIndex = 0;
done:
    return nFound;
}
