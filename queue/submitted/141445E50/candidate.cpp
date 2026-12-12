struct Obj141445E50
{
    char pad0[8];
    unsigned long long n8;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
};

// 0x0000000141445E50
bool sub_0000000141445E50(const Obj141445E50* pThis)
{
    return pThis->n20 == pThis->n10 - pThis->n8;
}
