struct Object_1409CDEA0
{
    char pad00[0x10];
    unsigned char bFlag0 : 1;       // 0x10
    unsigned char bKeep : 1;
    unsigned char bSrc7 : 1;
    unsigned char bTgt1 : 1;
    unsigned char bTgt2 : 1;
    unsigned char bTgt0 : 1;
    unsigned char bSrc1 : 1;
    unsigned char bSrc0 : 1;
    unsigned char bSrc3a : 1;       // 0x11
    unsigned char bSrc3b : 1;
    unsigned char nRest11 : 6;
    char pad12[0x68 - 0x12];
    unsigned char bT0 : 1;          // 0x68
    unsigned char bT1 : 1;
    unsigned char bT2 : 1;
    unsigned char nRest68 : 5;
    char pad69[0x118 - 0x69];
    unsigned short bS0 : 1;         // 0x118
    unsigned short bS1 : 1;
    unsigned short bS2 : 1;
    unsigned short bS3 : 1;
    unsigned short bS4 : 1;
    unsigned short bS5 : 1;
    unsigned short bS6 : 1;
    unsigned short bS7 : 1;
    unsigned short nRest118 : 8;
};

// Copies flag bits from the fields at 0x68 and 0x118 into the flag bytes at 0x10.
// 0x00000001409CDEA0
void sub_00000001409CDEA0(Object_1409CDEA0* pObject)
{
    pObject->bFlag0 = 0;
    pObject->bSrc7 = pObject->bS7;
    pObject->bTgt1 = pObject->bT1;
    pObject->bTgt2 = pObject->bT2;
    pObject->bTgt0 = pObject->bT0;
    pObject->bSrc1 = pObject->bS1;
    pObject->bSrc0 = pObject->bS0;
    pObject->bSrc3a = pObject->bS3;
    pObject->bSrc3b = pObject->bS3;
}
