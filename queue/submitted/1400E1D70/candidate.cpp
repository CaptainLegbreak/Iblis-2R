#pragma pack(push, 1)
struct Key_100AE0
{
    unsigned char nKind;
    unsigned char nSub;
    int nId;
};
#pragma pack(pop)

struct Unit
{
    char pad000[0xF8];
    void* p0F8;                             // 0x0F8
};
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Heap_1400E1D70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
inline void FreeMemory_1400E1D70(void* pMemory)
{
    if (pMemory)
    {
        sub_000000014075F1C0();
        reinterpret_cast<Heap_1400E1D70*>((char*)&allocator)->Free(pMemory);
    }
}

// Frees the memory at +0xF8 of the unit the message names.
// 0x00000001400E1D70
void sub_00000001400E1D70(const Key_100AE0* pKey)
{
    Key_100AE0 tKey = *pKey;
    Unit* pUnit = CLIENT_FindUnit(tKey.nId, tKey.nSub);
    if (pUnit)
    {
        FreeMemory_1400E1D70(pUnit->p0F8);
        pUnit->p0F8 = nullptr;
    }
}
