struct D2Inner140A58C90Strc
{
    char pad0x00[0xBC];
    int nBC;                            // 0xBC
};

struct D2Object140A58C90Strc
{
    void* p0;                           // 0x00
    D2Inner140A58C90Strc* pInner;       // 0x08
};

// 0x0000000140A58C90
void sub_0000000140A58C90(D2Object140A58C90Strc* pObject)
{
    if (pObject->pInner)
    {
        pObject->pInner->nBC = -1;
    }
}
