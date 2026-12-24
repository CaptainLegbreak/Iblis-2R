struct D2Object140A78B00Strc
{
    char pad0x00[0x0C];
    int nC;                             // 0x0C
    int n10;                            // 0x10
    int n14;                            // 0x14
    int n18;                            // 0x18
};

// 0x0000000140A78B00
bool sub_0000000140A78B00(D2Object140A78B00Strc* pObject)
{
    return pObject->nC < pObject->n14 || pObject->n18 != 0;
}
