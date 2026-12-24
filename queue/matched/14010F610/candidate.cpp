// Tears down a unit's client side: runs its class's removal hook, resets its pending state, then frees it by id.
struct sub_0000000140087B30_State;

struct ClassRecord_000000014010F610
{
    char _unk0x00[0x32];
    short nHook;                                    // 0x32
};

struct Unit_1400EE480
{
    int nType;                                      // 0x000
    int nClassId;                                   // 0x004
    unsigned int dwUnitId;                          // 0x008
    char _unk0x00C[0xA8 - 0x0C];
    sub_0000000140087B30_State* pA8;           // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int nFlags124;                           // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nSlot;                            // 0x1BD
};

void* sub_00000001400C5F30(unsigned char nType, int nId);   // 0x00000001400C5F30
// iblis: differs the first argument is the unit's data-table slot byte (movzx ecx, byte [+0x1BD]), as in the three other units that pass a slot
struct Item_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State* pState);   // 0x0000000140087B30
void CUNIT_RemoveServerSideUnit(int, int);   // 0x0000000140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(unsigned long long nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

// 0x000000014010F610
void sub_000000014010F610(Unit_1400EE480* pUnit)
{
    if (!pUnit)
        return;

    ClassRecord_000000014010F610* pRecord = (ClassRecord_000000014010F610*)sub_00000001400C5F30(pUnit->nSlot, pUnit->nClassId);
    if (pRecord && pRecord->nHook >= 0)
    {
        void* pHook = ((void*)sub_000000014011C0A0(pUnit, pRecord->nHook));
        if (pHook)
            sub_00000001400EE480(pHook, pUnit, 0);
    }

    sub_0000000140087B30_State* pA8 = pUnit->pA8;
    pUnit->pA8 = 0;
    if (pA8)
        sub_0000000140087B30(pA8);

    if (pUnit->nFlags124 & 0x200000)
        CUNIT_RemoveServerSideUnit(pUnit->dwUnitId, pUnit->nType);
    else
        CLIENT_RemoveUnit(pUnit->dwUnitId, pUnit->nType);
}
