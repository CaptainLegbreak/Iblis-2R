struct Result_140B29A20
{
    int nValue;

    Result_140B29A20(int nNewValue) : nValue(nNewValue) {}
};

extern void* g_0000000141DEB0B8;   // 0x0000000141DEB0B8
bool sub_0000000140B75820(void* pTable, void* pKey, int* pExtra);   // 0x0000000140B75820

struct Query_140B29A20
{
    Result_140B29A20 Find(void** ppKey);
};

// 0x0000000140B29A20
Result_140B29A20 Query_140B29A20::Find(void** ppKey)
{
    int nExtra = 0;
    return Result_140B29A20(sub_0000000140B75820(g_0000000141DEB0B8, *ppKey, &nExtra) ? 2 : 1);
}
