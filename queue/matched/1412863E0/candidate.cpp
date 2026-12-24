struct sub_000000014130BAD0Entry
{
    void* sub_0000000141288210(void* const& pValue);   // 0x0000000141288210
};

void* sub_0000000141288320(void* pTable, void* pKey);   // 0x0000000141288320

struct sub_00000001412863E0Strc
{
    void* pUnk0;
    char table8[8];
};

// 0x00000001412863E0
void* sub_00000001412863E0(sub_00000001412863E0Strc* p, void* pKey, void* pValue)
{
    sub_000000014130BAD0Entry* pEntry = (sub_000000014130BAD0Entry*)sub_0000000141288320(p->table8, pKey);
    return pEntry->sub_0000000141288210(pValue);
}
