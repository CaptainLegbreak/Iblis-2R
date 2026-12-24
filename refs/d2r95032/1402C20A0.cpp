struct D2Object1402C20A0Strc
{
    char pad0x00[0x18];
    void* p18;                          // 0x18
    char pad0x20[0x28 - 0x20];
    void* p28;                          // 0x28
};

void sub_0000000140297B50(unsigned char nFirst, void* p18, void* p28, unsigned char nSecond);   // 0x0000000140297B50

// 0x00000001402C20A0
void sub_00000001402C20A0(D2Object1402C20A0Strc* pObject, unsigned char nFirst, unsigned char nSecond)
{
    sub_0000000140297B50(nFirst, pObject->p18, pObject->p28, nSecond);
}
