struct D2Object14104FAA0Strc
{
    int n0;                             // 0x00
    int n4;                             // 0x04
};

// 0x000000014104FAA0
void sub_000000014104FAA0(D2Object14104FAA0Strc* pObject, int nValue)
{
    pObject->n0 = (nValue << 2) | 1;
    pObject->n4 = 0;
}
