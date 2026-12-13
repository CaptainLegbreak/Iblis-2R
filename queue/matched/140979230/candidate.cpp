struct GlobalAllocator_140979230
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
struct Member_00000001415BD600;
void sub_0000000140843FB0(Member_00000001415BD600* pMember);   // 0x0000000140843FB0
struct Entry_140979230
{
    void* pKey;   // 0x00
    char aMember[0x18];   // 0x08
};
struct Array_140979230
{
    Entry_140979230* pData;   // 0x00
    long long nCount;   // 0x08
    long long nCapacity;   // 0x10, negative when the storage is not owned
};
// 0x0000000140979230
void sub_0000000140979230(Array_140979230* pArray)
{
    Entry_140979230* pEntry = pArray->pData;
    Entry_140979230* pEnd = pEntry + pArray->nCount;
    for (; pEntry != pEnd; ++pEntry)
        sub_0000000140843FB0((Member_00000001415BD600*)pEntry->aMember);
    if (pArray->nCapacity < 0)
        return;
    if (pArray->pData)
        reinterpret_cast<GlobalAllocator_140979230*>(&g_0000000141D0CEA0)->Free(pArray->pData);
    pArray->pData = nullptr;
}
