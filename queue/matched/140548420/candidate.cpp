struct sub_140548420_Entry
{
    float aValues[12];
};

struct sub_140548420_Array
{
    char pad0[0x38];
    sub_140548420_Entry* pBegin;
    sub_140548420_Entry* pEnd;
};

// 0x0000000140548420
void sub_0000000140548420(sub_140548420_Array* pArray, unsigned long long nIndex)
{
    // The last entry is copied into a local first: assigned directly, the loads and stores interleave.
    sub_140548420_Entry tEntry = pArray->pEnd[-1];
    pArray->pBegin[nIndex] = tEntry;
    --pArray->pEnd;
}
