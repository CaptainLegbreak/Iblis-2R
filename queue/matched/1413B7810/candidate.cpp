struct Obj1413B7810
{
    char pad0[8];
    unsigned long long n8;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
};

// 0x00000001413B7810
bool sub_00000001413B7810(const Obj1413B7810* pThis)
{
    return pThis->n20 == pThis->n10 - pThis->n8;
}
