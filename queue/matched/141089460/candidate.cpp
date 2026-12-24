struct D2Object141089460Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x60 - 0x38];              // 0x38
    char a60[0x88 - 0x60];              // 0x60
    char a88[8];                       // 0x88
};

void sub_00000001410847C0(void* p8, void* p10, void* p38, void* p60, void* p88);   // 0x00000001410847C0

// 0x0000000141089460
void sub_0000000141089460(D2Object141089460Strc* pObject)
{
    sub_00000001410847C0(pObject->p8, pObject->a10, pObject->a38, pObject->a60, pObject->a88);
}
