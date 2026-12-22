// Queues a "unit added" event (type 0) for a unit: its owner pointer (+0xD8), the unit, its type and id, and the
// unit's 0x60-byte transform from 0x140565530, appended to the event list at +0x1010.
struct Entry_14057BEF0
{
    unsigned long long aData[16];
};
struct Array_14057BEF0;
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_000000014057BDF0(Array_14057BEF0* pThis, const Entry_14057BEF0* pEntry);   // 0x000000014057BDF0

struct Transform_140565790
{
    float aValues[24];                      // 0x60 bytes
};
struct Unit_140565790
{
    int nType;                              // 0x00
    int nId;                                // 0x04
    char pad08[0xD8 - 0x08];
    void* pOwner;                           // 0xD8
};

struct Event_140565790
{
    int nKind;                              // 0x00
    void* pOwner;                           // 0x08
    Unit_140565790* pUnit;                  // 0x10
    int nType;                              // 0x18
    int nId;                                // 0x1C
    Transform_140565790 tTransform;         // 0x20
};
struct World_140565790
{
    char pad0000[0x1010];
    unsigned char aEvents[1];               // 0x1010

    Transform_140565790 GetTransform(Unit_140565790* pUnit);   // 0x0000000140565530
    void OnUnitAdded(Unit_140565790** ppUnit);
};

// 0x0000000140565790
void World_140565790::OnUnitAdded(Unit_140565790** ppUnit)
{
    Unit_140565790* pUnit = *ppUnit;
    Event_140565790 tEvent;
    tEvent.nKind = 0;
    tEvent.pUnit = pUnit;
    tEvent.pOwner = pUnit->pOwner;
    tEvent.nType = pUnit->nType;
    tEvent.nId = pUnit->nId;
    tEvent.tTransform = GetTransform(pUnit);
    sub_000000014057BDF0((Array_14057BEF0*)aEvents, (const Entry_14057BEF0*)&tEvent);
}
