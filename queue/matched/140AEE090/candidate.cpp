struct D2Child140AEE090Strc
{
    void* p0;                           // 0x00
    int n8;                             // 0x08
};

struct D2Object140AEE090Strc
{
    char pad0x00[0x10];
    int n10;                            // 0x10
    char pad0x14[0x40 - 0x14];
    D2Child140AEE090Strc* pChild;       // 0x40
};

// 0x0000000140AEE090
bool sub_0000000140AEE090(D2Object140AEE090Strc* pObject)
{
    return pObject->n10 == 1 && pObject->pChild->n8 == 0;
}
