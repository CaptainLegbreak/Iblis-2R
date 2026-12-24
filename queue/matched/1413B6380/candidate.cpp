struct Obj1413B6380
{
    char pad0[0x10];
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
    unsigned long long n28;
};

// 0x00000001413B6380
bool sub_00000001413B6380(const Obj1413B6380* pThis)
{
    return pThis->n28 == pThis->n18 - pThis->n10;
}
