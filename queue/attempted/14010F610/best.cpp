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
    sub_0000000140087B30_State* pPending;           // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                           // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nSlot;                            // 0x1BD
};

void* sub_00000001400C5F30(unsigned char nType, int nId);   // 0x00000001400C5F30
// iblis: differs the first argument is the unit's data-table slot byte (movzx ecx, byte [+0x1BD]), as in the three other units that pass a slot
struct Item_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State* pState);   // 0x0000000140087B30
void sub_0000000140067750(int, int);   // 0x0000000140067750
void sub_0000000140067700(unsigned int dwUnitId, int nUnitType);   // 0x0000000140067700
// iblis: differs the type is passed as the whole dword here (mov edx, dword), not a zero-extended byte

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

    sub_0000000140087B30_State* pPending = pUnit->pPending;
    pUnit->pPending = 0;
    if (pPending)
        sub_0000000140087B30(pPending);

    if (pUnit->dwFlags & 0x200000)
        sub_0000000140067750(pUnit->dwUnitId, pUnit->nType);
    else
        sub_0000000140067700(pUnit->dwUnitId, pUnit->nType);
}
