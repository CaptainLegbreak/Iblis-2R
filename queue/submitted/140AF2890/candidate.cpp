struct D2Object140AF2890Strc
{
    char pad0x00[0x0C];
    int nC;                             // 0x0C
    int n10;                            // 0x10
    int n14;                            // 0x14
    int n18;                            // 0x18
};

// 0x0000000140AF2890
bool sub_0000000140AF2890(D2Object140AF2890Strc* pObject)
{
    return pObject->nC < pObject->n14 || pObject->n18 != 0;
}
