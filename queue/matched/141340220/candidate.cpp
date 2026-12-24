void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Record_141340220
{
    char aUnk000[0x8];
    void* pData;          // 0x08
    int nSize;            // 0x10
    char aUnk014[0x1C];
    unsigned char nFlags; // 0x30
    char aUnk031[0x7];
    int nValue;           // 0x38
};

// 0x0000000141340220
void sub_0000000141340220(Record_141340220* pRecord, void* pTarget)
{
    if (pRecord->nFlags & 1)
    {
        int nValue = pRecord->nValue;
        sub_00000001409F1D20(pTarget, 8);
        sub_00000001409F1D20(pTarget, nValue);
    }
    sub_00000001409F1B30(pTarget, pRecord->pData, pRecord->nSize);
}
