#include "D2Assert.h"

typedef unsigned char uint8_t;

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char unk0x20[0x68 - 0x20];
    D2StatListStrc* pPrevious;              // 0x68
    char unk0x70[0xD0 - 0x70];
    D2StatListStrc* pMyLastList;            // 0xD0
};

struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListStrc* pStatListEx;            // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct D2PropertyStrc
{
    short nProperty;                        // 0x00
    char unk0x02[0x0E];
};

struct Matrix_1402CD250;
struct Buffer_14022DED0
{
    void* p00;                              // 0x00
    bool b08;                               // 0x08
};

D2PropertyStrc* sub_00000001402CD250(Matrix_1402CD250* pMatrix, int nRow, int nGroup);   // 0x00000001402CD250
void sub_00000001402CFC60(uint8_t nVersion, int nMode, D2UnitStrc* pArg3, D2UnitStrc* pUnit, void* pArg5, int nArg6, int nArg7, void* pArg8, D2PropertyStrc* pEvent, int nArg10, int nArg11, void* pArg12);   // 0x00000001402CFC60
void sub_000000014022DED0(D2UnitStrc* pUnit, char* szText, int nUnused, bool bArg, const char* szArg, void* pArg6, Buffer_14022DED0* pBuffer);   // 0x000000014022DED0
void sub_0000000140252850(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140252850
void sub_0000000140253270(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140253270

inline uint8_t UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

inline D2StatListStrc* STATLIST_GetStatListFromFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pList = pUnit->pStatListEx;
    if (!pList || !(pList->dwFlags & 0x80000000))
        return nullptr;
    for (pList = pList->pMyLastList; pList; pList = pList->pPrevious)
        if (pList->dwFlags & nFlag)
            return pList;
    return nullptr;
}

// SKILLDESC_BuildItemPropText (Iblis-Codex): writes the text of a set of item properties, by giving the item those
// properties for a moment, and cuts the newline at its end.
// 0x000000014022B520
void sub_000000014022B520(D2UnitStrc* pItem, Matrix_1402CD250* pProperties, int nGroup, char* szText, int nUnused, const char* szArg)
{
    const uint8_t nVersion = UNITS_GetVersion(pItem);
    for (int i = 0; i < 3; ++i)
    {
        D2PropertyStrc* pProperty = sub_00000001402CD250(pProperties, i, nGroup);
        if (!pProperty || pProperty->nProperty < 0)
            break;
        sub_00000001402CFC60(nVersion, 2, nullptr, pItem, pProperties, i, nGroup, nullptr, pProperty, 0, 0x40, nullptr);
    }
    Buffer_14022DED0 tBuffer;
    tBuffer.b08 = false;
    sub_000000014022DED0(pItem, szText, 0, false, szArg, nullptr, &tBuffer);   // the original third argument isn't known: the callee ignores it
    if (D2StatListStrc* pStatList = STATLIST_GetStatListFromFlag(pItem, 0x40))
    {
        sub_0000000140252850(pItem->nVersion, pStatList);
        if (!(pStatList->dwFlags & 0x80000000))
            sub_0000000140253270(pItem->nVersion, pStatList);
    }
    if (szText[strlen(szText) - 1] == '\n')
        szText[strlen(szText) - 1] = 0;
}
