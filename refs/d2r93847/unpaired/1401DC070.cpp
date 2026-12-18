// Constructor of a 0x28-byte record: two ints, two floats, a pointer at +0x18 and two cleared pointers. Written
// from the disassembly as a plain function.

struct sub_00000001401DC070_Record
{
    int nFirst;                                      // +0x00
    int nSecond;                                     // +0x04
    float fFirst;                                    // +0x08
    float fSecond;                                   // +0x0C
    void* pFirst;                                    // +0x10
    void* pData;                                     // +0x18
    void* pSecond;                                   // +0x20
};

// 0x00000001401DC070
sub_00000001401DC070_Record* sub_00000001401DC070(sub_00000001401DC070_Record* pRecord, int nFirst, int nSecond, float fFirst, float fSecond, void* pData)
{
    pRecord->pFirst = nullptr;
    pRecord->pSecond = nullptr;
    pRecord->pData = pData;
    pRecord->fFirst = fFirst;
    pRecord->fSecond = fSecond;
    pRecord->nFirst = nFirst;
    pRecord->nSecond = nSecond;
    return pRecord;
}
