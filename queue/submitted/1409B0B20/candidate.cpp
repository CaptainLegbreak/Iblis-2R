struct SourceBits_1409B0B20
{
    unsigned char bLow : 1;
    unsigned char nMid : 2;
};

struct DescBits_1409B0B20
{
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char nMid : 2;
    unsigned char bLow : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
    unsigned char c0 : 1;
    unsigned char c1 : 1;
};

struct Object_1409B0B20
{
    char _pad000[0x10];
    DescBits_1409B0B20 tDesc;       // 0x10
    char _pad012[0x68 - 0x12];
    SourceBits_1409B0B20 tSource;   // 0x68
    char _pad069[0x118 - 0x69];
    bool bFlag;                     // 0x118
};

// 0x00000001409B0B20
void sub_00000001409B0B20(Object_1409B0B20* pObject)
{
    pObject->tDesc.b0 = 0;
    pObject->tDesc.b2 = 1;
    pObject->tDesc.nMid = pObject->tSource.nMid;
    pObject->tDesc.bLow = pObject->tSource.bLow;
    pObject->tDesc.b6 = 0;
    pObject->tDesc.b7 = pObject->bFlag;
    pObject->tDesc.c0 = 1;
    pObject->tDesc.c1 = 1;
}
