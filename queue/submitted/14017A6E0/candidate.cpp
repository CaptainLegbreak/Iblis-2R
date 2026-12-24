struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
struct Record_1400C5F30
{
    char _unk0x000[0x32];
    short sound;                                       // +0x032
    char _unk0x034[0x1A9 - 0x34];
    unsigned char nRunFrame;                           // +0x1A9
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
struct Item_14011C0A0;
struct Owner_14011C0A0;
struct Unit_1400EE480;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
struct sub_0000000140087B30_State;
void sub_0000000140087B30(sub_0000000140087B30_State*);   // 0x0000000140087B30
void CUNIT_RemoveServerSideUnit(int, int);   // 0x0000000140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern "C" float __cdecl ceilf(float);   // 0x0000000141518C38

struct Missile_14017A6E0
{
    char _unk0x00[0xC];
    short nMissile;                                    // +0x0C
    char _unk0x0E[0x14 - 0xE];
    float fFrame;                                      // +0x14
    char _unk0x18[0x30 - 0x18];
    int nLoops;                                        // +0x30
};
struct Unit_14017A6E0
{
    int nType;                                         // +0x000
    int nClass;                                        // +0x004
    unsigned int dwUnitId;                             // +0x008
    char _unk0x00C[0x10 - 0xC];
    Missile_14017A6E0* pMissile;                   // +0x010
    char _unk0x018[0xA8 - 0x18];
    sub_0000000140087B30_State* pLight;                // +0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                              // +0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                            // +0x1BD
};

inline unsigned char GetVersion_14017A6E0(const Unit_14017A6E0* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline Missile_14017A6E0* GetMissile_14017A6E0(Unit_14017A6E0* pUnit)
{
    return pUnit && pUnit->nType == 3 ? pUnit->pMissile : nullptr;
}
inline int GetFrame_14017A6E0(const Unit_14017A6E0* pUnit)
{
    if (pUnit->nType == 3 && pUnit->pMissile)
        return static_cast<int>(ceilf(pUnit->pMissile->fFrame / 40.0f));
    return 0;
}
inline void SetFrame_14017A6E0(Unit_14017A6E0* pUnit, int nFrame)
{
    if (pUnit->nType == 3 && pUnit->pMissile)
        pUnit->pMissile->fFrame = static_cast<float>(nFrame * 40);
}

// Counts down the loops of a missile that follows its owner, and ends it when they are used up.
// 0x14017A6E0
void sub_000000014017A6E0(Unit_14017A6E0* pUnit, Unit* pOwner)
{
    const unsigned char nVersion = GetVersion_14017A6E0(pUnit);
    if (sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pUnit)) != pOwner)
        return;
    Missile_14017A6E0* const pMissile = GetMissile_14017A6E0(pUnit);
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
        const Record_1400C5F30* const pRecord = sub_00000001400C5F30(pUnit->nVersion, 0x44);
        if (pRecord && pRecord->sound >= 0)
        {
            Item_14011C0A0* const pSound = sub_000000014011C0A0((Unit_1400EE480*)(reinterpret_cast<Owner_14011C0A0*>(pUnit)), pRecord->sound);
            if (pSound)
                sub_00000001400EE480(pSound, reinterpret_cast<Unit_1400EE480*>(pUnit), 0);
        }
        sub_0000000140087B30_State* const pLight = pUnit->pLight;
        pUnit->pLight = nullptr;
        if (pLight)
            sub_0000000140087B30(pLight);
        if (pUnit->dwFlags & 0x200000)
            CUNIT_RemoveServerSideUnit(pUnit->dwUnitId, pUnit->nType);
        else
            CLIENT_RemoveUnit(pUnit->dwUnitId, pUnit->nType);
        return;
    }
    const Record_1400C5F30* const pRecord = sub_00000001400C5F30(nVersion, pUnit->nClass);
    if (GetFrame_14017A6E0(pUnit) > pRecord->nRunFrame)
        SetFrame_14017A6E0(pUnit, pRecord->nRunFrame);
}
