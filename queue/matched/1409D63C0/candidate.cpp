struct D2Object1409D63C0Strc
{
    char pad0x00[0x114];
    int n114;                           // 0x114
};

[[noreturn]] void sub_000000014156F810(D2Object1409D63C0Strc* pObject, int n);   // 0x000000014156F810

// 0x00000001409D63C0
void sub_00000001409D63C0(D2Object1409D63C0Strc* pObject, int n)
{
    pObject->n114 = n;
    sub_000000014156F810(pObject, 1);
}
