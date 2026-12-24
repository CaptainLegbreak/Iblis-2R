struct sub_1404D9BD0_Entry
{
    float aValues[12];
};

struct sub_1404D9BD0_Array
{
    char pad0[0x38];
    sub_1404D9BD0_Entry* pBegin;
    sub_1404D9BD0_Entry* pEnd;
};

// 0x00000001404D9BD0
void sub_00000001404D9BD0(sub_1404D9BD0_Array* pArray, unsigned long long nIndex)
{
    // The last entry is copied into a local first: assigned directly, the loads and stores interleave.
    sub_1404D9BD0_Entry tEntry = pArray->pEnd[-1];
    pArray->pBegin[nIndex] = tEntry;
    --pArray->pEnd;
}
