// Forwards a request about a record with its two lists and two counts, or returns 0 when there is no record.
struct sub_00000001402C1AD0_Record
{
    char unk0x00[0x30];
    void* pFirst;    // +0x30
    char unk0x38[0x10];
    void* pSecond;   // +0x48
    int nFirst;      // +0x50
    int nSecond;     // +0x54
};

int sub_00000001402DBF10(int nA, void* pSecond, void* pFirst, int nB, int nFirst, int nSecond);   // 0x00000001402DBF10

// 0x00000001402C1AD0
int sub_00000001402C1AD0(unsigned char bA, unsigned char bB, const sub_00000001402C1AD0_Record* pRecord)
{
    int nA = bA;
    if (!pRecord)
        return 0;
    return sub_00000001402DBF10(nA, pRecord->pSecond, pRecord->pFirst, bB, pRecord->nFirst, pRecord->nSecond);
}
