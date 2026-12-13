void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Record_141409BB0
{
    char aUnk000[0x8];
    void* pData;                // 0x08
    int nSize;                  // 0x10
    char aUnk014[0x1C];
    unsigned int nHasBits;      // 0x30

    bool HasFirst() const { return (nHasBits & 1) != 0; }
    bool HasSecond() const { return ((nHasBits >> 1) & 1) != 0; }
    char aUnk034[0x4];
    unsigned long long nFirst;  // 0x38
    unsigned long long nSecond; // 0x40
};

// Writes the record's two 64-bit varint fields (tags 8 and 0x10) when set, then its unknown fields.
// 0x0000000141409BB0
void sub_0000000141409BB0(Record_141409BB0* pRecord, void* pTarget)
{
    if (pRecord->HasFirst())
    {
        unsigned long long nValue = pRecord->nFirst;
        sub_0000000140A6BA30(pTarget, 8);
        sub_0000000140A6BC10(pTarget, nValue);
    }
    if (pRecord->HasSecond())
    {
        unsigned long long nValue = pRecord->nSecond;
        sub_0000000140A6BA30(pTarget, 0x10);
        sub_0000000140A6BC10(pTarget, nValue);
    }
    sub_0000000140A6B840(pTarget, pRecord->pData, pRecord->nSize);
}
