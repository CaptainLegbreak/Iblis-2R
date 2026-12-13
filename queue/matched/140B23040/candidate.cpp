struct Entry140B23040 { char data[0x28]; };
struct Obj140B23040
{
    void* p0;
    Entry140B23040* pEntries;
    char pad10[0x10];
    unsigned int nIndex;
};

// 0x0000000140B23040
Entry140B23040* sub_0000000140B23040(Obj140B23040* pThis)
{
    return &pThis->pEntries[pThis->nIndex];
}
