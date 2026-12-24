struct D2Object1410895F0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x60 - 0x38];              // 0x38
    char a60[0x88 - 0x60];              // 0x60
    char a88[8];                       // 0x88
};

void sub_0000000141084100(void* p8, void* p10, void* p38, void* p60, void* p88);   // 0x0000000141084100

// 0x00000001410895F0
void sub_00000001410895F0(D2Object1410895F0Strc* pObject)
{
    sub_0000000141084100(pObject->p8, pObject->a10, pObject->a38, pObject->a60, pObject->a88);
}
