struct Entry140AA9170 { char data[0x28]; };
struct Obj140AA9170
{
    void* p0;
    Entry140AA9170* pEntries;
    char pad10[0x10];
    unsigned int nIndex;
};

// 0x0000000140AA9170
Entry140AA9170* sub_0000000140AA9170(Obj140AA9170* pThis)
{
    return &pThis->pEntries[pThis->nIndex];
}
