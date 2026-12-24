struct alignas(16) sub_140508EA0_Entry
{
    float aValues[12];
};

struct sub_140508EA0_Array
{
    char pad0[0x38];
    sub_140508EA0_Entry* pBegin;
    sub_140508EA0_Entry* pEnd;
};

// 0x0000000140508EA0
void sub_0000000140508EA0(sub_140508EA0_Array* pArray, unsigned long long nIndex)
{
    // The last entry is copied into a local first: assigned directly, the loads and stores interleave.
    sub_140508EA0_Entry tEntry = pArray->pEnd[-1];
    pArray->pBegin[nIndex] = tEntry;
    --pArray->pEnd;
}
