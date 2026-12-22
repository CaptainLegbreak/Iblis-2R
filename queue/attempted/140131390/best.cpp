// The retail assert, with the halt's unused message argument passed as an empty tag (the caller loads nothing into
// rdx, as the image shows for this function).
struct NoMessage_140131390 {};
extern "C" const char* __cdecl FOG_GetReturnAddress();                                              // 0x00000001407C0760
void FOG_DisplayHalt(int nCategory, NoMessage_140131390 tMessage, const char* pReturnAddress, int nLine);   // 0x00000001407C0350
// iblis: differs the verified definition takes a message string it never reads; this caller passes nothing in its slot
extern "C" [[noreturn]] void __cdecl exit(int nCode);                                               // 0x00000001415765C8
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, NoMessage_140131390{}, FOG_GetReturnAddress(), 0); exit(-1); }

// Ends a missile's client side: plays its class's end hook, plays the class's end sound unless that skill already runs
// on it (looped when it rides a live target), resets its pending state, then frees it by id.
struct sub_0000000140098180_State;

struct ClassRecord_140131390
{
    char _unk0x00[0x32];
    short nHook;                                    // 0x32
    char _unk0x34[0x36 - 0x34];
    short nSound;                                   // 0x36
};

struct MissileData_140131390
{
    char _unk0x00[0x50];
    char aTarget[0x08];                             // 0x50
    bool bHasTarget;                                // 0x58
};

struct Unit_0000000140130B20
{
    int nType;                                      // 0x000
    int nClassId;                                   // 0x004
    unsigned int dwUnitId;                          // 0x008
    char _unk0x00C[0x10 - 0x0C];
    MissileData_140131390* pMissileData;            // 0x010
    char _unk0x018[0xA8 - 0x18];
    sub_0000000140098180_State* pPending;           // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                           // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nSlot;                            // 0x1BD
};

void* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
// iblis: differs the first argument is the unit's data-table slot byte (movzx ecx, byte [+0x1BD]), as in the three other units that pass a slot
void* sub_00000001401414C0(Unit_0000000140130B20* pUnit, int nHook);   // 0x00000001401414C0
void sub_000000014010D840(void* pHook, Unit_0000000140130B20* pUnit, int nFlags);   // 0x000000014010D840
void sub_000000014010F530(int nSoundId, void* pUnit, void* p3, int nFlags, bool b5);   // 0x000000014010F530
// iblis: differs the fourth argument is a 32-bit flag here (sbb r9d / and r9d,3), not a pointer
void sub_0000000140098180(sub_0000000140098180_State* pState);   // 0x0000000140098180
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs the type is passed as the whole dword here (mov edx, dword), not a zero-extended byte


inline void* GetTarget_140131390(Unit_0000000140130B20* pUnit)
{
    if (pUnit->nType == 3)
    {
        MissileData_140131390* pData = pUnit->pMissileData;
        if (pData && pData->bHasTarget)
            return pData->aTarget;
    }
    return nullptr;
}

// 0x0000000140131390
void sub_0000000140131390(Unit_0000000140130B20* pUnit)
{
    unsigned char nSlot;
    int nClassId;
    if (!pUnit)
    {
        nSlot = 0;
        nClassId = -1;
    }
    else
    {
        nSlot = pUnit->nSlot;
        nClassId = pUnit->nClassId;
    }
    ClassRecord_140131390* pRecord = (ClassRecord_140131390*)sub_00000001400DD730(nSlot, nClassId);
    if (pRecord->nHook >= 0)
    {
        void* pHook = sub_00000001401414C0(pUnit, pRecord->nHook);
        if (pHook)
            sub_000000014010D840(pHook, pUnit, 0);
    }

    D2_ASSERT(pUnit);
    pRecord = (ClassRecord_140131390*)sub_00000001400DD730(pUnit->nSlot, pUnit->nClassId);
    if (pRecord && pRecord->nSound >= 0 && !sub_00000001401414C0(pUnit, pRecord->nSound))
        sub_000000014010F530(pRecord->nSound, pUnit, nullptr, GetTarget_140131390(pUnit) ? 3 : 0, false);

    sub_0000000140098180_State* pPending = pUnit->pPending;
    pUnit->pPending = 0;
    if (pPending)
        sub_0000000140098180(pPending);

    if (pUnit->dwFlags & 0x200000)
        sub_000000014006EEE0(pUnit->dwUnitId, pUnit->nType);
    else
        sub_000000014006EE70(pUnit->dwUnitId, pUnit->nType);
}
