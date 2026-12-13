void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Record_1413CE9F0
{
    char aUnk000[0x8];
    void* pData;          // 0x08
    int nSize;            // 0x10
    char aUnk014[0x1C];
    unsigned char nFlags; // 0x30
    char aUnk031[0x7];
    int nValue;           // 0x38
};

// 0x00000001413CE9F0
void sub_00000001413CE9F0(Record_1413CE9F0* pRecord, void* pTarget)
{
    if (pRecord->nFlags & 1)
    {
        int nValue = pRecord->nValue;
        sub_0000000140A6BA30(pTarget, 8);
        sub_0000000140A6BA30(pTarget, nValue);
    }
    sub_0000000140A6B840(pTarget, pRecord->pData, pRecord->nSize);
}
