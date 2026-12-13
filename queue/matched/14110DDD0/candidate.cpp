struct D2Object14110DDD0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x60 - 0x38];              // 0x38
    char a60[8];                        // 0x60
};

void sub_0000000141107400(void* p8, void* p10, void* p38, void* p60);   // 0x0000000141107400

// 0x000000014110DDD0
void sub_000000014110DDD0(D2Object14110DDD0Strc* pObject)
{
    sub_0000000141107400(pObject->p8, pObject->a10, pObject->a38, pObject->a60);
}
