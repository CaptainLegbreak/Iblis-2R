struct D2Object1409637B0Strc
{
    char pad0x00[0x114];
    int n114;                           // 0x114
};

[[noreturn]] void sub_00000001414E11D0(D2Object1409637B0Strc* pObject, int n);   // 0x00000001414E11D0

// 0x00000001409637B0
void sub_00000001409637B0(D2Object1409637B0Strc* pObject, int n)
{
    pObject->n114 = n;
    sub_00000001414E11D0(pObject, 1);
}
