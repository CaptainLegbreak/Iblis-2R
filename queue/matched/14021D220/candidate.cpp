struct Key14021D220
{
    int n0;
    unsigned int n4;
};

// 0x000000014021D220
int sub_000000014021D220(const Key14021D220* pA, const Key14021D220* pB)
{
    if (pA->n4 > pB->n4)
        return 1;
    return pA->n4 < pB->n4 ? -1 : 0;
}
