struct Obj1414449C0
{
    char pad0[0x10];
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
    unsigned long long n28;
};

// 0x00000001414449C0
bool sub_00000001414449C0(const Obj1414449C0* pThis)
{
    return pThis->n28 == pThis->n18 - pThis->n10;
}
