struct alignas(16) sub_1405778B0_Entry
{
    float aValues[12];
};

struct sub_1405778B0_Array
{
    char pad0[0x38];
    sub_1405778B0_Entry* pBegin;
    sub_1405778B0_Entry* pEnd;
};

// 0x00000001405778B0
void sub_00000001405778B0(sub_1405778B0_Array* pArray, unsigned long long nIndex)
{
    // The last entry is copied into a local first: assigned directly, the loads and stores interleave.
    sub_1405778B0_Entry tEntry = pArray->pEnd[-1];
    pArray->pBegin[nIndex] = tEntry;
    --pArray->pEnd;
}
