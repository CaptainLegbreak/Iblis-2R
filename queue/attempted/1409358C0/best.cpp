struct Owner_1409358C0
{
    char a0000[0x1AF0];
    unsigned int nFlags;                // 0x1AF0
    char a1AF4[0x14];
    bool bActive;                       // 0x1B08

    bool IsActive() const { return bActive; }
};

struct Link_1409358C0
{
    char a00[8];
    Owner_1409358C0* pOwner;            // 0x08
};

struct Unit_1409358C0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual Link_1409358C0* GetLink();  // 0x50

    char a08[0x50];
    unsigned int nState;                // 0x58
    int nMode;                          // 0x5C
    char a60[4];
    int nKind;                          // 0x64
};

struct Levels_1409358C0
{
    char a000[0x104];
    int nBase;                          // 0x104
    int nMin;                           // 0x108
    int nMax;                           // 0x10C
};

struct Condition_1409358C0
{
    char a00[8];
    int nWanted;                        // 0x08
    char a0C[4];
    Levels_1409358C0* pLevels;          // 0x10
};

inline bool HasFlag_1409358C0(unsigned int nFlags, int nBit)
{
    return (nFlags >> nBit) & 1;
}

// The level the owner's flags select: the base, one above or two above it, clamped to the allowed range;
// 0 when no flag is set.
inline int SelectLevel_1409358C0(const Levels_1409358C0* pLevels, unsigned int nFlags)
{
    int nLevel;
    if ((nFlags & 0x60) == 0x60)
        nLevel = pLevels->nBase;
    else if (HasFlag_1409358C0(nFlags, 5))
        nLevel = pLevels->nBase + 1;
    else if (HasFlag_1409358C0(nFlags, 6))
        nLevel = pLevels->nBase + 2;
    else
        return 0;
    const int nMin = pLevels->nMin;
    const int nMax = pLevels->nMax;
    if (nLevel < nMin)
        return nMin;
    return nLevel > nMax ? nMax : nLevel;
}

// Whether the unit qualifies: its owner is active, its state, mode and kind fit, and the level its owner's flags
// select (clamped to the allowed range, or 0 when no flag is set) is the wanted one.
// 0x00000001409358C0
bool sub_00000001409358C0(const Condition_1409358C0* pCondition, void* pUnused, Unit_1409358C0** ppUnit)
{
    Unit_1409358C0* pUnit = *ppUnit;
    Link_1409358C0* pLink = pUnit->GetLink();
    if (!pLink)
        return false;
    Owner_1409358C0* pOwner = pLink->pOwner;
    if (!pOwner || !pOwner->IsActive())
        return false;
    if (pUnit->nState > 2)
        return false;
    if (static_cast<unsigned int>(pUnit->nMode - 6) <= 1)
        return false;
    if (static_cast<unsigned int>(pUnit->nKind - 2) > 1)
        return false;
    const unsigned int nFlags = pOwner->nFlags;
    const Levels_1409358C0* pLevels = pCondition->pLevels;
    const int nWanted = pCondition->nWanted;
    const bool bMatches = nWanted == SelectLevel_1409358C0(pLevels, nFlags);
    if (!bMatches)
        return false;
    return true;
}
