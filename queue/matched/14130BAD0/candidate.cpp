struct sub_000000014130BAD0Entry
{
    void* sub_000000014130E800(void* const& pValue);   // 0x000000014130E800
};

void* sub_000000014130E910(void* pTable, void* pKey);   // 0x000000014130E910

struct sub_000000014130BAD0Strc
{
    void* pUnk0;
    char table8[8];
};

// 0x000000014130BAD0
void* sub_000000014130BAD0(sub_000000014130BAD0Strc* p, void* pKey, void* pValue)
{
    sub_000000014130BAD0Entry* pEntry = (sub_000000014130BAD0Entry*)sub_000000014130E910(p->table8, pKey);
    return pEntry->sub_000000014130E800(pValue);
}
