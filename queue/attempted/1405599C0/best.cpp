struct Table_1405599C0;

struct Slot_1405599C0
{
    volatile unsigned int nValue;   // bits 0..19: record index, 0xFFFFF when free
};

struct Record_1405599C0
{
    char aData[0x28];
};

struct Index_1405599C0
{
    void* pUnknown;                 // 0x00
    Slot_1405599C0** pBegin;        // 0x08
    Slot_1405599C0** pEnd;          // 0x10
    char pad18[0x38 - 0x18];
    Record_1405599C0* pRecords;     // 0x38
};

Index_1405599C0* sub_000000014058EF00(Table_1405599C0* pTable);   // 0x000000014058EF00

// A handle: slot in bits 0..7, bucket in bits 8..19.
struct Handle_1405599C0
{
    unsigned int nSlot : 8;
    unsigned int nBucket : 12;
    unsigned int nGeneration : 12;
};
// Looks up a record by handle: bits 8..19 pick the bucket, bits 0..7 the slot.
// 0x00000001405599C0
Record_1405599C0* sub_00000001405599C0(Table_1405599C0* pTable, Handle_1405599C0 tHandle)
{
    Index_1405599C0* pIndex = sub_000000014058EF00(pTable);
    unsigned long long nBucket = tHandle.nBucket;
    if (nBucket < (unsigned long long)(pIndex->pEnd - pIndex->pBegin))
    {
        Slot_1405599C0* pSlots = pIndex->pBegin[nBucket];
        if (pSlots)
        {
            unsigned long long nSlot = tHandle.nSlot;
            if ((pSlots[nSlot].nValue & 0xFFFFF) != 0xFFFFF)
                return &pIndex->pRecords[pSlots[nSlot].nValue];
        }
    }
    return nullptr;
}
