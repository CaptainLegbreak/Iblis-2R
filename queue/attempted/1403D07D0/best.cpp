struct Unit
{
    int nType;                              // 0x000
    int n004;
    int nId;                                // 0x008
    int nMode;                              // 0x00C
    char pad0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    unsigned int nFlagsEx;                  // 0x128
};
void SetStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410

struct Array_1400AD4E0;
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0
struct Array_1400AD4E0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    int* End() { return pData + nCount; }
    int* Find(const int& nValue)
    {
        int* p = pData;
        for (int* pEnd = pData + nCount; p != pEnd; ++p)
        {
            if (*p == nValue)
                break;
        }
        return p;
    }
    void PushBack(const int& nValue)
    {
        unsigned long long nIndex = &nValue - pData;
        if (nCount == nCapacity)
            sub_00000001400AD4E0(this, nCapacity + 1);
        int* pSlot = &pData[nCount];
        if (nIndex < nCount)
            *pSlot = pData[nIndex];
        else
            *pSlot = nValue;
        ++nCount;
    }
};

struct Game_1403D07D0
{
    char pad0x00000[0x18FC0];
    Array_1400AD4E0 tUnits;                 // 0x18FC0
};

// Whether the unit is dead.
inline bool IsDead(const Unit* pUnit)
{
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->nMode == 0 || pUnit->nMode == 0x11;
    case 1:
        return pUnit->nMode == 0 || pUnit->nMode == 0xC;
    default:
        return (pUnit->nFlagsEx & 0x4000000) != 0;
    }
}

// Puts a living unit on the game's list, once, and clears its stat 210.
// 0x00000001403D07D0
void sub_00000001403D07D0(Game_1403D07D0* pGame, Unit* pUnit)
{
    if (!pUnit)
        return;
    {
        const int nId = pUnit->nId;
        if ((pUnit->nFlags & 0x10000) || IsDead(pUnit))
            return;
        Array_1400AD4E0& tUnits = pGame->tUnits;
        if (tUnits.Find(nId) != tUnits.End())
        {
            pUnit->nFlags |= 0x20000;
            return;
        }
        tUnits.PushBack(nId);
        pUnit->nFlags |= 0x20000;
    }
    SetStat(pUnit, 210, 0, 0);
}
