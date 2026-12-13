struct Record_140784FA0
{
    long long nId;                          // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    short n10;                              // 0x10
    int a14[6];                             // 0x14
    void* p30;                              // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    void* p40;                              // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    short n50;                              // 0x50
    char n52;                               // 0x52
};

// 0x0000000140784FA0
void sub_0000000140784FA0(Record_140784FA0* pRecord)
{
    pRecord->n0C = -1;
    pRecord->n10 = 0;
    pRecord->p30 = nullptr;
    pRecord->n38 = 0;
    pRecord->p40 = nullptr;
    pRecord->n48 = 0;
    pRecord->n08 = 0;
    pRecord->n50 = 0;
    pRecord->n52 = 0;
    for (int i = 0; i < 6; ++i)
        pRecord->a14[i] = -1;
    pRecord->n3C = -1;
    pRecord->nId = -1;
    pRecord->n4C = -1;
}
