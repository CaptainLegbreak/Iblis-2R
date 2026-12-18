// 0x00000001402F9BB0  D2Common\src\Stats\Stats.cpp
// From Iblis-Codex's STATLIST_InsertStatModOrFail (1.14d). In D2R the mod-stat list is a vector at +0xC0:
// the insert opens a one-element gap and returns the opened range; the id goes into it.
#include "D2Assert.h"

struct D2ItemStatCostTxt
{
    unsigned char unk0x00[5];
    unsigned char nFlags;
};
struct D2IntRangeStrc
{
    int* pFirst;
    int* pLast;
    void* unk0x10;   // the frame shows a 24-byte result; this member is never read here
};
struct D2IntVectorStrc
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;

    D2IntRangeStrc OpenGap(int* pPosition, int nCount);   // 0x00000001402F8590
};
struct D2StatListExStrc
{
    unsigned char unk0x00[0x1C];
    int dwFlags;
    unsigned char unk0x20[0xA0];
    D2IntVectorStrc ModStats;
};

extern const unsigned int gLesserUndeadClassMask; // 0x0000000141D996DC

D2ItemStatCostTxt* ITEMS_GetItemStatCostTxtRecord(unsigned char nDataFlag, int nStatId);   // 0x00000001402D9730
int STATLIST_FindModStatInsertIndex(D2IntVectorStrc* pModStats, int nLayer_StatId);   // 0x00000001402F9920

// 0x00000001402F9BB0
void STATLIST_InsertStatModOrFail(unsigned char nDataFlag, D2StatListExStrc* pStatListEx, int nLayer_StatId)
{
#line 227 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pStatListEx->dwFlags < 0);
    if (pStatListEx->dwFlags >= 0)
    {
        return;
    }

    const int nStatId = (unsigned short)(nLayer_StatId >> 16);
    switch (nStatId)
    {
    case 6:
    case 8:
    case 10:
    case 13:
    case 14:
        return;
    default:
        break;
    }

    D2ItemStatCostTxt* pItemStatCostTxtRecord = ITEMS_GetItemStatCostTxtRecord(nDataFlag, nStatId);
    if (!pItemStatCostTxtRecord || !(gLesserUndeadClassMask & pItemStatCostTxtRecord->nFlags))
    {
        return;
    }

    const int nIndex = STATLIST_FindModStatInsertIndex(&pStatListEx->ModStats, nLayer_StatId);
    if (nIndex < 0)
    {
        return;
    }

    const D2IntRangeStrc tRange = pStatListEx->ModStats.OpenGap(&pStatListEx->ModStats.pBegin[nIndex], 1);
    if (tRange.pFirst == tRange.pLast)
    {
        *tRange.pLast = nLayer_StatId;
    }
    else
    {
        *tRange.pFirst = nLayer_StatId;
    }
}
