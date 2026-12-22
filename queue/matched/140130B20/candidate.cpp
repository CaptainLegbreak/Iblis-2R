// Tears down a unit's client side: runs its class's removal hook, resets its pending state, then frees it by id.
struct sub_0000000140098180_State;

struct ClassRecord_0000000140130B20
{
    char _unk0x00[0x32];
    short nHook;                                    // 0x32
};

struct Unit_14010D840
{
    int nType;                                      // 0x000
    int nClassId;                                   // 0x004
    unsigned int dwUnitId;                          // 0x008
    char _unk0x00C[0xA8 - 0x0C];
    sub_0000000140098180_State* pPending;           // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                           // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nSlot;                            // 0x1BD
};

void* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
// iblis: differs the first argument is the unit's data-table slot byte (movzx ecx, byte [+0x1BD]), as in the three other units that pass a slot
struct Item_1401414C0;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
void sub_0000000140098180(sub_0000000140098180_State* pState);   // 0x0000000140098180
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs the type is passed as the whole dword here (mov edx, dword), not a zero-extended byte

// 0x0000000140130B20
void sub_0000000140130B20(Unit_14010D840* pUnit)
{
    if (!pUnit)
        return;

    ClassRecord_0000000140130B20* pRecord = (ClassRecord_0000000140130B20*)sub_00000001400DD730(pUnit->nSlot, pUnit->nClassId);
    if (pRecord && pRecord->nHook >= 0)
    {
        void* pHook = ((void*)sub_00000001401414C0(pUnit, pRecord->nHook));
        if (pHook)
            sub_000000014010D840(pHook, pUnit, 0);
    }

    sub_0000000140098180_State* pPending = pUnit->pPending;
    pUnit->pPending = 0;
    if (pPending)
        sub_0000000140098180(pPending);

    if (pUnit->dwFlags & 0x200000)
        sub_000000014006EEE0(pUnit->dwUnitId, pUnit->nType);
    else
        sub_000000014006EE70(pUnit->dwUnitId, pUnit->nType);
}
