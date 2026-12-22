struct Object_1409BDF50
{
    char pad00[0x10];
    unsigned char bFlag0 : 1;       // 0x10
    unsigned char bKeep : 1;
    unsigned char bSrc0 : 1;
    unsigned char bTgt1 : 1;
    unsigned char bTgt2 : 1;
    unsigned char bTgt0 : 1;
    unsigned char bSrc2 : 1;
    unsigned char bSrc1 : 1;
    unsigned char bSrc13a : 1;       // 0x11
    unsigned char bSrc13b : 1;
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
    unsigned short nMid118 : 9;
    unsigned short bS13 : 1;
    unsigned short nRest118 : 2;
};

// Copies flag bits from the fields at 0x68 and 0x118 into the flag bytes at 0x10.
// 0x00000001409BDF50
void sub_00000001409BDF50(Object_1409BDF50* pObject)
{
    pObject->bFlag0 = 0;
    pObject->bSrc0 = pObject->bS0;
    pObject->bTgt1 = pObject->bT1;
    pObject->bTgt2 = pObject->bT2;
    pObject->bTgt0 = pObject->bT0;
    pObject->bSrc2 = pObject->bS2;
    pObject->bSrc1 = pObject->bS1;
    pObject->bSrc13a = pObject->bS13;
    pObject->bSrc13b = pObject->bS13;
}
