struct D2Object141088E00Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x60 - 0x38];              // 0x38
    char a60[0x98 - 0x60];              // 0x60
    char a98[8];                       // 0x98
};

void sub_00000001410860D0(void* p8, void* p10, void* p38, void* p60, void* p98);   // 0x00000001410860D0

// 0x0000000141088E00
void sub_0000000141088E00(D2Object141088E00Strc* pObject)
{
    sub_00000001410860D0(pObject->p8, pObject->a10, pObject->a38, pObject->a60, pObject->a98);
}
