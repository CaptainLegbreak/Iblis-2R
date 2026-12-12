struct D2Object140AC92C0Strc
{
    char pad0x00[0x118];
    void* p118;                         // 0x118
    void* p120;                         // 0x120
};

// 0x0000000140AC92C0
void sub_0000000140AC92C0(D2Object140AC92C0Strc* pObject, void* p1, void* p2, int* pCount)
{
    if (*pCount <= 0)
    {
        pObject->p118 = p1;
        pObject->p120 = p2;
    }
}
