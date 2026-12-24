struct SourceBits_14093DED0
{
    unsigned char bLow : 1;
    unsigned char nMid : 2;
};

struct DescBits_14093DED0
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

struct Object_14093DED0
{
    char _pad000[0x10];
    DescBits_14093DED0 tDesc;       // 0x10
    char _pad012[0x68 - 0x12];
    SourceBits_14093DED0 tSource;   // 0x68
    char _pad069[0x118 - 0x69];
    bool bFlag;                     // 0x118
};

// 0x000000014093DED0
void sub_000000014093DED0(Object_14093DED0* pObject)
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
