struct D2Object14110D820Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x60 - 0x38];              // 0x38
    char a60[0x88 - 0x60];              // 0x60
    char a88[8];                       // 0x88
};

void sub_0000000141108B80(void* p8, void* p10, void* p38, void* p60, void* p88);   // 0x0000000141108B80

// 0x000000014110D820
void sub_000000014110D820(D2Object14110D820Strc* pObject)
{
    sub_0000000141108B80(pObject->p8, pObject->a10, pObject->a38, pObject->a60, pObject->a88);
}
