// TEXT_BuildItemPropTextB
// After Iblis-Codex's TEXT_BuildItemPropTextB (1.14d 0x004E6720, Source/D2Client/Unknown_004E4670.cpp): applies up to
// three properties of a record to the item, appends their text to the caller's 1024-character buffer, frees the stat
// list that held them and trims a trailing newline.
#include "D2Assert.h"

extern "C" unsigned long long strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char _unk0x20[0x68 - 0x20];
    D2StatListStrc* pNext;                  // 0x68
    char _unk0x70[0xD0 - 0x70];
    D2StatListStrc* pFirst;                 // 0xD0
};

struct D2UnitStrc
{
    char _unk0x00[0x88];
    D2StatListStrc* pStatList;              // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2PropertyStrc
{
    short nProperty;                        // 0x00
};

struct Optional_1401E7110
{
    void* pValue;                           // 0x00
    bool bHasValue;                         // 0x08
    Optional_1401E7110() : bHasValue(false) {}
    Optional_1401E7110(const Optional_1401E7110& o) : bHasValue(false) { if (o.bHasValue) { pValue = o.pValue; bHasValue = true; } }
};

D2PropertyStrc* sub_00000001402838E0(void* pRecord, int nIndex, int nArg3);   // 0x00000001402838E0
void sub_0000000140286440(unsigned char nVersion, int nMode, void* pUnit, D2UnitStrc* pItem, void* pRecord, int nIndex, int nArg7, void* pArg8, const D2PropertyStrc* pProperty, int nState, int nArg11, void* pArg12);   // 0x0000000140286440
void sub_00000001401E9AA0(D2UnitStrc* pItem, char* szText, int nArg3, bool bFlag, void* pArg5, void* pArg6, Optional_1401E7110 tOptional);   // 0x00000001401E9AA0
void sub_000000014020D2B0(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x000000014020D610

__forceinline unsigned long long StrCopy(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize)
    {
        unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}

__forceinline unsigned long long StrCat(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    return nDestLength + StrCopy(szDest + nDestLength, nRoom, szSource);
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2StatListStrc* pStatList = pUnit->pStatList;
    if (!pStatList || pStatList->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pList = pStatList->pFirst; pList; pList = pList->pNext)
    {
        if (pList->dwFlags & nFlag)
            return pList;
    }
    return nullptr;
}

// 0x00000001401E7110
void TEXT_BuildItemPropTextB(D2UnitStrc* pItem, void* pRecord, int nArg3, char* szText, int nArg5, void* pArg6)
{
    const unsigned char nVersion = !pItem ? 0 : pItem->nDataSet;
    for (int i = 0; i < 3; ++i)
    {
        const D2PropertyStrc* pProperty = sub_00000001402838E0(pRecord, i, nArg3);
        if (!pProperty || pProperty->nProperty < 0)
            break;
        sub_0000000140286440(nVersion, 5, nullptr, pItem, pRecord, i, nArg3, nullptr, pProperty, 0, 0x40, nullptr);
    }

    char szBuffer[1024] = {};
    sub_00000001401E9AA0(pItem, szBuffer, nArg5, true, pArg6, nullptr, Optional_1401E7110());
    StrCat(szText, 1024, szBuffer);

    D2_ASSERT(pItem);
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndFlag(pItem, 0x40);
    if (pStatList)
    {
        sub_000000014020D2B0(pItem->nDataSet, pStatList);
        if (pStatList->dwFlags >= 0)
            STATLIST_FreeStatList(pItem->nDataSet, pStatList);
    }

    if (szText[strlen(szText) - 1] == '\n')
        szText[strlen(szText) - 1] = 0;
}
