struct D2Inner140AD2A20Strc
{
    char pad0x00[0xBC];
    int nBC;                            // 0xBC
};

struct D2Object140AD2A20Strc
{
    void* p0;                           // 0x00
    D2Inner140AD2A20Strc* pInner;       // 0x08
};

// 0x0000000140AD2A20
void sub_0000000140AD2A20(D2Object140AD2A20Strc* pObject)
{
    if (pObject->pInner)
    {
        pObject->pInner->nBC = -1;
    }
}
