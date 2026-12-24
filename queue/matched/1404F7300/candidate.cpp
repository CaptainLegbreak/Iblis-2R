struct sub_00000001404F74E0_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_00000001404F74E0_Event
{
    int nType;                           // +0x00
    void* pData;                         // +0x08
    sub_00000001404F74E0_Unit* pUnit;    // +0x10
    int nIndex;                          // +0x18
    int nSubIndex;                       // +0x1C
    long long unk0x20;
    long long unk0x28;
    long long unk0x30;
    long long unk0x38;
    long long unk0x40;
    long long unk0x48;
    long long unk0x50;
    long long unk0x58;
    long long unk0x60;
    long long unk0x68;
    long long unk0x70;
    long long unk0x78;

    sub_00000001404F74E0_Event() {}
};

struct Dispatcher_1404F7300
{
    char unk0x00[0x1010];
    char aQueue[0x8];   // +0x1010
};

struct Array_14050D4E0;
struct Entry_14050D4E0;
void sub_000000014050D3E0(Array_14050D4E0* pQueue, const Entry_14050D4E0* pEvent);   // 0x000000014050D3E0

struct Record_1400C5F30
{
    char gap[0xB8];
    unsigned char nFlags;   // +0xB8
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int); // 0x00000001400C5F30

struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500*); // 0x0000000140067500

struct Missile_1404F7300
{
    int nType;                         // +0x00
    int nClassId;                      // +0x04
    char unk0x08[0xD0];
    void* pData;                       // +0xD8
    char unk0xE0[0xDD];
    unsigned char nVersion;            // +0x1BD
};

struct Source_1404F7300
{
    Missile_1404F7300* pMissile;          // +0x00
    sub_00000001404F74E0_Unit* pTarget;   // +0x08
};

static __forceinline Record_1400C5F30* GetMissileRecord(unsigned char nVersion, int nClassId) { return sub_00000001400C5F30(nVersion, nClassId); }
inline int GetMissileFlags_1404F7300(Missile_1404F7300* pMissile)
{
    if (pMissile && pMissile->nType == 3)
    {
        Record_1400C5F30* pRecord = GetMissileRecord(pMissile->nVersion, pMissile->nClassId);
        if (pRecord)
            return pRecord->nFlags;
    }
    return 0;
}

// Queues event 9 for a missile and its target: the target's data, the missile's data and owner, and the missile
// record's flag byte split into its low and high nibbles.
// 0x00000001404F7300
void sub_00000001404F7300(Dispatcher_1404F7300* pDispatcher, Source_1404F7300* pSource)
{
    sub_00000001404F74E0_Event tEvent;
    tEvent.pUnit = pSource->pTarget;
    tEvent.nType = 9;
    tEvent.pData = pSource->pTarget->pData;
    *(void**)&tEvent.nIndex = pSource->pMissile->pData;
    int nFlags = GetMissileFlags_1404F7300(pSource->pMissile);
    ((int*)&tEvent.unk0x28)[0] = nFlags & 0xF;
    ((int*)&tEvent.unk0x28)[1] = nFlags & 0xF0;
    tEvent.unk0x20 = (long long)sub_0000000140067500((Unit_140067500*)pSource->pMissile);
    sub_000000014050D3E0(reinterpret_cast<Array_14050D4E0*>(pDispatcher->aQueue), reinterpret_cast<const Entry_14050D4E0*>(&tEvent));
}
