void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Record_14137AD90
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
// 0x000000014137AD90
void sub_000000014137AD90(Record_14137AD90* pRecord, void* pTarget)
{
    if (pRecord->HasFirst())
    {
        unsigned long long nValue = pRecord->nFirst;
        sub_00000001409F1D20(pTarget, 8);
        sub_00000001409F1F00(pTarget, nValue);
    }
    if (pRecord->HasSecond())
    {
        unsigned long long nValue = pRecord->nSecond;
        sub_00000001409F1D20(pTarget, 0x10);
        sub_00000001409F1F00(pTarget, nValue);
    }
    sub_00000001409F1B30(pTarget, pRecord->pData, pRecord->nSize);
}
