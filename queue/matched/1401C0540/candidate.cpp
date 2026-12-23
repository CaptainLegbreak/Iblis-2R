struct Unit;
struct Unit_14006EC60;
Unit* sub_000000014006EC60(Unit_14006EC60*);   // 0x000000014006EC60
struct Record_1400DD730
{
    char _unk0x000[0x32];
    short sound;                                       // +0x032
    char _unk0x034[0x1A9 - 0x34];
    unsigned char nRunFrame;                           // +0x1A9
};
Record_1400DD730* sub_00000001400DD730(unsigned char, int);   // 0x00000001400DD730
struct Item_1401414C0;
struct Owner_1401414C0;
struct Unit_14010D840;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
struct sub_0000000140098180_State;
void sub_0000000140098180(sub_0000000140098180_State*);   // 0x0000000140098180
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs the caller passes the unit's whole type in edx
extern "C" float __cdecl ceilf(float);   // 0x00000001415A72F8

struct Missile_1401C0540
{
    char _unk0x00[0xC];
    short nMissile;                                    // +0x0C
    char _unk0x0E[0x14 - 0xE];
    float fFrame;                                      // +0x14
    char _unk0x18[0x30 - 0x18];
    int nLoops;                                        // +0x30
};
struct Unit_1401C0540
{
    int nType;                                         // +0x000
    int nClass;                                        // +0x004
    unsigned int dwUnitId;                             // +0x008
    char _unk0x00C[0x10 - 0xC];
    Missile_1401C0540* pMissile;                   // +0x010
    char _unk0x018[0xA8 - 0x18];
    sub_0000000140098180_State* pLight;                // +0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                              // +0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                            // +0x1BD
};

inline unsigned char GetVersion_1401C0540(const Unit_1401C0540* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline Missile_1401C0540* GetMissile_1401C0540(Unit_1401C0540* pUnit)
{
    return pUnit && pUnit->nType == 3 ? pUnit->pMissile : nullptr;
}
inline int GetFrame_1401C0540(const Unit_1401C0540* pUnit)
{
    if (pUnit->nType == 3 && pUnit->pMissile)
        return static_cast<int>(ceilf(pUnit->pMissile->fFrame / 40.0f));
    return 0;
}
inline void SetFrame_1401C0540(Unit_1401C0540* pUnit, int nFrame)
{
    if (pUnit->nType == 3 && pUnit->pMissile)
        pUnit->pMissile->fFrame = static_cast<float>(nFrame * 40);
}

// Counts down the loops of a missile that follows its owner, and ends it when they are used up.
// 0x1401C0540
void sub_00000001401C0540(Unit_1401C0540* pUnit, Unit* pOwner)
{
    const unsigned char nVersion = GetVersion_1401C0540(pUnit);
    if (sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pUnit)) != pOwner)
        return;
    Missile_1401C0540* const pMissile = GetMissile_1401C0540(pUnit);
    if (!pMissile || pMissile->nMissile != 0x33)
        return;
    const int* const pLoops = &pMissile->nLoops;
    if (pLoops)
    {
        int nLoops = *pLoops;
        nLoops--;
        if (nLoops > 0)
        {
            pUnit->pMissile->nLoops = nLoops;
            return;
        }
    }
    if (pUnit->nClass == 0x44)
    {
        const Record_1400DD730* const pRecord = sub_00000001400DD730(pUnit->nVersion, 0x44);
        if (pRecord && pRecord->sound >= 0)
        {
            Item_1401414C0* const pSound = sub_00000001401414C0((Unit_14010D840*)(reinterpret_cast<Owner_1401414C0*>(pUnit)), pRecord->sound);
            if (pSound)
                sub_000000014010D840(pSound, reinterpret_cast<Unit_14010D840*>(pUnit), 0);
        }
        sub_0000000140098180_State* const pLight = pUnit->pLight;
        pUnit->pLight = nullptr;
        if (pLight)
            sub_0000000140098180(pLight);
        if (pUnit->dwFlags & 0x200000)
            sub_000000014006EEE0(pUnit->dwUnitId, pUnit->nType);
        else
            sub_000000014006EE70(pUnit->dwUnitId, pUnit->nType);
        return;
    }
    const Record_1400DD730* const pRecord = sub_00000001400DD730(nVersion, pUnit->nClass);
    if (GetFrame_1401C0540(pUnit) > pRecord->nRunFrame)
        SetFrame_1401C0540(pUnit, pRecord->nRunFrame);
}
