struct sub_0000000140565F30_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_0000000140565F30_Event
{
    int nType;                           // +0x00
    void* pData;                         // +0x08
    sub_0000000140565F30_Unit* pUnit;    // +0x10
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

    sub_0000000140565F30_Event() {}
};

struct Dispatcher_140565D50
{
    char unk0x00[0x1010];
    char aQueue[0x8];   // +0x1010
};

struct Array_14057BEF0;
struct Entry_14057BEF0;
void sub_000000014057BDF0(Array_14057BEF0* pQueue, const Entry_14057BEF0* pEvent);   // 0x000000014057BDF0

struct Record_1400DD730
{
    char gap[0xB8];
    unsigned char nFlags;   // +0xB8
};
Record_1400DD730* sub_00000001400DD730(unsigned char, int); // 0x00000001400DD730

struct Unit_14006EC60;
struct Unit;
Unit* sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60

struct Missile_140565D50
{
    int nType;                         // +0x00
    int nClassId;                      // +0x04
    char unk0x08[0xD0];
    void* pData;                       // +0xD8
    char unk0xE0[0xDD];
    unsigned char nVersion;            // +0x1BD
};

struct Source_140565D50
{
    Missile_140565D50* pMissile;          // +0x00
    sub_0000000140565F30_Unit* pTarget;   // +0x08
};

static __forceinline Record_1400DD730* GetMissileRecord(unsigned char nVersion, int nClassId) { return sub_00000001400DD730(nVersion, nClassId); }
inline int GetMissileFlags_140565D50(Missile_140565D50* pMissile)
{
    if (pMissile && pMissile->nType == 3)
    {
        Record_1400DD730* pRecord = GetMissileRecord(pMissile->nVersion, pMissile->nClassId);
        if (pRecord)
            return pRecord->nFlags;
    }
    return 0;
}

// Queues event 9 for a missile and its target: the target's data, the missile's data and owner, and the missile
// record's flag byte split into its low and high nibbles.
// 0x0000000140565D50
void sub_0000000140565D50(Dispatcher_140565D50* pDispatcher, Source_140565D50* pSource)
{
    sub_0000000140565F30_Event tEvent;
    tEvent.pUnit = pSource->pTarget;
    tEvent.nType = 9;
    tEvent.pData = pSource->pTarget->pData;
    *(void**)&tEvent.nIndex = pSource->pMissile->pData;
    int nFlags = GetMissileFlags_140565D50(pSource->pMissile);
    ((int*)&tEvent.unk0x28)[0] = nFlags & 0xF;
    ((int*)&tEvent.unk0x28)[1] = nFlags & 0xF0;
    tEvent.unk0x20 = (long long)sub_000000014006EC60((Unit_14006EC60*)pSource->pMissile);
    sub_000000014057BDF0(reinterpret_cast<Array_14057BEF0*>(pDispatcher->aQueue), reinterpret_cast<const Entry_14057BEF0*>(&tEvent));
}
