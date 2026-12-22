struct PlayerFlags_140993E50
{
    unsigned int nLow : 5;
    bool bFirst : 1;                // bit 5
    bool bSecond : 1;               // bit 6
};

struct Player_140993E50
{
    char gap0000[0x1AF0];
    PlayerFlags_140993E50 tFlags;   // 0x1AF0
    char gap1AF4[0x14];
    bool bActive;                   // 0x1B08
};

struct Holder_140993E50
{
    char gap00[8];
    Player_140993E50* pPlayer;      // 0x08
};

struct Unit_140993E50
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual Holder_140993E50* GetHolder();   // 0x50
    char gap08[0x50];
    unsigned int nState;            // 0x58
    unsigned int nMode;             // 0x5C
    char gap60[4];
    unsigned int nStage;            // 0x64
};

struct Context_140993E50
{
    Unit_140993E50* pUnit;
};

struct Range_140993E50
{
    char gap000[0x104];
    int nBase;                      // 0x104
    int nMin;                       // 0x108
    int nMax;                       // 0x10C
};

inline int Clamp_140993E50(int nValue, int nMin, int nMax)
{
    return nValue < nMin ? nMin : (nValue > nMax ? nMax : nValue);
}

struct Condition_140993E50
{
    char gap00[8];
    int nWanted;                    // 0x08
    Range_140993E50* pRange;        // 0x10

    // The level the player's flags give: the base for both flags, one more for 0x20 alone, two more for 0x40 alone,
    // kept within the range; 0 with neither flag.
    int GetLevel(PlayerFlags_140993E50 tFlags) const
    {
        const Range_140993E50* pLevels = pRange;
        int nLevel;
        if (tFlags.bFirst && tFlags.bSecond)
            nLevel = pLevels->nBase;
        else if (tFlags.bFirst)
            nLevel = pLevels->nBase + 1;
        else if (tFlags.bSecond)
            nLevel = pLevels->nBase + 2;
        else
            return 0;
        return Clamp_140993E50(nLevel, pLevels->nMin, pLevels->nMax);
    }

    bool sub_0000000140993E50(void* pUnused, Context_140993E50* pContext);
};

// True when the unit's player is active, the unit is in an allowed state (state 2 or below, mode not 6 or 7, stage 1
// or below) and the level from the player's flags is the wanted one.
// 0x0000000140993E50
bool Condition_140993E50::sub_0000000140993E50(void* pUnused, Context_140993E50* pContext)
{
    Unit_140993E50* pUnit = pContext->pUnit;
    Holder_140993E50* pHolder = pUnit->GetHolder();
    if (!pHolder || !pHolder->pPlayer || !pHolder->pPlayer->bActive)
        return false;
    if (pUnit->nState > 2 || pUnit->nMode - 6 <= 1 || pUnit->nStage > 1)
        return false;
    if (nWanted != GetLevel(pHolder->pPlayer->tFlags))
        return false;
    return true;
}
