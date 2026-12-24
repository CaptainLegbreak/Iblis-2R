// Queues a "unit added" event (type 0) for a unit: its owner pointer (+0xD8), the unit, its type and id, and the
// unit's 0x60-byte transform from 0x1404F6AE0, appended to the event list at +0x1010.
struct Entry_14050D4E0
{
    unsigned long long aData[16];
};
struct Array_14050D4E0;
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_000000014050D3E0(Array_14050D4E0* pThis, const Entry_14050D4E0* pEntry);   // 0x000000014050D3E0

struct Transform_1404F6D40
{
    float aValues[24];                      // 0x60 bytes
};
struct Unit_1404F6D40
{
    int nType;                              // 0x00
    int nId;                                // 0x04
    char pad08[0xD8 - 0x08];
    void* pOwner;                           // 0xD8
};

struct Event_1404F6D40
{
    int nKind;                              // 0x00
    void* pOwner;                           // 0x08
    Unit_1404F6D40* pUnit;                  // 0x10
    int nType;                              // 0x18
    int nId;                                // 0x1C
    Transform_1404F6D40 tTransform;         // 0x20
};
struct World_1404F6D40
{
    char pad0000[0x1010];
    unsigned char aEvents[1];               // 0x1010

    Transform_1404F6D40 GetTransform(Unit_1404F6D40* pUnit);   // 0x00000001404F6AE0
    void OnUnitAdded(Unit_1404F6D40** ppUnit);
};

// 0x00000001404F6D40
void World_1404F6D40::OnUnitAdded(Unit_1404F6D40** ppUnit)
{
    Unit_1404F6D40* pUnit = *ppUnit;
    Event_1404F6D40 tEvent;
    tEvent.nKind = 0;
    tEvent.pUnit = pUnit;
    tEvent.pOwner = pUnit->pOwner;
    tEvent.nType = pUnit->nType;
    tEvent.nId = pUnit->nId;
    tEvent.tTransform = GetTransform(pUnit);
    sub_000000014050D3E0((Array_14050D4E0*)aEvents, (const Entry_14050D4E0*)&tEvent);
}
