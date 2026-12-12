struct sub_0000000140189130Result
{
    sub_0000000140189130Result() {}
    void* pNode;
    void* pPrev;
    void* pNext;
    bool bInserted;
};

struct sub_0000000140189130Table
{
    sub_0000000140189130Result sub_0000000140140430(const int& nKey);   // 0x0000000140140430
};

struct sub_0000000140189130Owner
{
    char pad0[0x38];
    sub_0000000140189130Table table;
};

struct sub_0000000140189130Strc
{
    void* pUnk0;
    sub_0000000140189130Owner* pOwner;
};

// 0x0000000140189130
void sub_0000000140189130(sub_0000000140189130Strc* p, const int* pKey)
{
    int nKey = *pKey;
    if (nKey)
    {
        sub_0000000140189130Owner* pOwner = p->pOwner;
        pOwner->table.sub_0000000140140430(nKey);
    }
}
