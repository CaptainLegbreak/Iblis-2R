struct Table_140587D10;

struct Slot_140563A20
{
    unsigned int nValue;   // bits 0..19: record index, 0xFFFFF when free
    bool IsUsed() const { return (nValue & 0xFFFFF) != 0xFFFFF; }
};

struct Bucket_140563A20
{
    Slot_140563A20 aSlots[256];
};

struct Index_140563A20
{
    void* pUnknown;               // 0x00
    Bucket_140563A20** pBegin;    // 0x08
    Bucket_140563A20** pEnd;      // 0x10
    char pad18[0x38 - 0x18];
    char* pRecords;               // 0x38, 0x250-byte records

    unsigned long long Size() const { return pEnd - pBegin; }
};

// Looks up a record by handle: bits 8..19 pick the bucket, bits 0..7 the slot.
Index_140563A20* sub_0000000140593820(Table_140587D10* pTable);   // 0x0000000140593820
// iblis: differs returns the index view of the table instead of void*

// 0x0000000140563A20
void* sub_0000000140563A20(Table_140587D10* pTable, unsigned int nHandle)
{
    Index_140563A20* pIndex = sub_0000000140593820(pTable);
    unsigned long long nBucket = (nHandle >> 8) & 0xFFF;
    if (nBucket < pIndex->Size())
    {
        Bucket_140563A20* pBucket = pIndex->pBegin[nBucket];
        if (pBucket)
        {
            const Slot_140563A20& tSlot = pBucket->aSlots[(unsigned char)nHandle];
            if (tSlot.IsUsed())
                return pIndex->pRecords + tSlot.nValue * 0x250ull;
        }
    }
    return nullptr;
}
