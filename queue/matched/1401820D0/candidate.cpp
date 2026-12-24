// 0x00000001401820D0  sets a unit's timer for a skill (at least the skill's own length) and the matching state's delay
#include "D2Assert.h"

struct Settings_077F30
{
    char pad0[0xC];
    int nFrame;              // 0x0C
    char pad10[8];
    float f18;
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct D2StatListStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    int dwStateNo;                          // 0x20
    float fDelay;                           // 0x24
    char pad28[0x68 - 0x28];
    D2StatListStrc* pPrevLink;              // 0x68
};

struct D2StatListExStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    char pad20[0x90 - 0x20];
    D2StatListStrc* pMyLastList;            // 0xD0
    D2StatListStrc* pMyStats;               // 0xD8
};

struct Unit_1401820D0
{
    char pad000[4];
    int nClassId;                           // 0x04
    char pad008[0x88 - 8];
    D2StatListExStrc* pStatListEx;          // 0x88
    char pad090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_14006E750
{
    char pad00[0x50];
    int nLength;                            // 0x50
};
Record_14006E750* sub_000000014006E750(unsigned char,int); // 0x000000014006E750

struct Timing_140182060;
bool sub_0000000140182060(void* pSource, void* pUnused, Timing_140182060* pTiming);   // 0x0000000140182060
int sub_000000014024A500(Unit_1401820D0* pUnit, int nFrame, int nArg, bool (*pfnDone)(void*, void*, Timing_140182060*));   // 0x000000014024A500

inline D2StatListStrc* FindState(D2StatListExStrc* pStatListEx, int nState)
{
    for (D2StatListStrc* pList = pStatListEx->pMyLastList; pList; pList = pList->pPrevLink)
    {
        if (pList->dwStateNo == nState)
            return pList;
    }
    for (D2StatListStrc* pList = pStatListEx->pMyStats; pList; pList = pList->pPrevLink)
    {
        if (pList->dwStateNo == nState)
            return pList;
    }
    return nullptr;
}

inline int GetClassId(const Unit_1401820D0* p)
{
    int n = -1;
    if (p)
        n = p->nClassId;
    return n;
}

inline Record_14006E750* GetRecord(Unit_1401820D0* pUnit)
{
    if (!pUnit)
        return sub_000000014006E750(0, GetClassId(pUnit));
    return sub_000000014006E750(pUnit->nVersion, GetClassId(pUnit));
}

// 0x00000001401820D0
void sub_00000001401820D0(Unit_1401820D0* pUnit, int nSteps, int nArg)
{
    Record_14006E750* pRecord = GetRecord(pUnit);
    if (pRecord && pRecord->nLength > nSteps)
        nSteps = pRecord->nLength;
    const auto nNow = g_0000000141D22448->nFrame;
    if (!sub_000000014024A500(pUnit, nNow + 40 * nSteps, nArg, sub_0000000140182060))
        return;
    D2_ASSERT(pUnit);
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx || pStatListEx->dwFlags >= 0)
        return;
    D2StatListStrc* pList = FindState(pStatListEx, 0xB9);
    if (!pList)
        return;
    if (nSteps > 0)
        pList->dwFlags |= 2;
    pList->fDelay = static_cast<float>(nSteps);
}
