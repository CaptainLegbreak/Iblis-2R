struct Key140264100
{
    int n0;
    unsigned int n4;
};

// 0x0000000140264100
int sub_0000000140264100(const Key140264100* pA, const Key140264100* pB)
{
    if (pA->n4 > pB->n4)
        return 1;
    return pA->n4 < pB->n4 ? -1 : 0;
}
