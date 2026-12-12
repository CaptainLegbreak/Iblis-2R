struct D2Object14110D1C0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x60 - 0x38];              // 0x38
    char a60[0x98 - 0x60];              // 0x60
    char a98[8];                       // 0x98
};

void sub_000000014110A490(void* p8, void* p10, void* p38, void* p60, void* p98);   // 0x000000014110A490

// 0x000000014110D1C0
void sub_000000014110D1C0(D2Object14110D1C0Strc* pObject)
{
    sub_000000014110A490(pObject->p8, pObject->a10, pObject->a38, pObject->a60, pObject->a98);
}
