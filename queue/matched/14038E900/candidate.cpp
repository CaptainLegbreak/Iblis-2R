struct D2Child1403E6EA0Strc
{
    char pad0x00[0x0C];
    int nType;                          // 0x0C
};

struct D2Object14038E900Strc
{
    void* p0;                           // 0x00
    D2Child1403E6EA0Strc* pChild;       // 0x08
};

struct Op;
int sub_000000014038E620(Op* op);   // 0x000000014038E620

// 0x000000014038E900
int sub_000000014038E900(D2Object14038E900Strc* pObject)
{
    if (pObject->pChild && pObject->pChild->nType == 2)
    {
        return sub_000000014038E620((Op*)pObject);
    }

    return 0;
}
