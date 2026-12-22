// Unlinks a node from every node it links to: each linked node gets a copy of its own link list with this node removed
// (the removed reference released, the last one moved into its slot), then this node's own list is set empty.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140F667E0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount;                // 0x08
};
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20

struct ArrayView_140F667E0
{
    RefCounted_140F667E0** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};
struct RefList_140F667E0
{
    RefCounted_140F667E0** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    RefList_140F667E0() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~RefList_140F667E0() { sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(this)); }
    void RemoveAt(unsigned int nIndex)
    {
        unsigned int nNewCount = nCount - 1;
        unsigned int nEnd = nIndex + 1;
        RefCounted_140F667E0** pEnd = pData + nEnd;
        for (long long i = (int)(nIndex - nEnd); i < 0; ++i)
        {
            RefCounted_140F667E0* pItem = pEnd[i];
            if (pItem && _InterlockedExchangeAdd(&pItem->nRefCount, -1) == 1)
                pItem->Destroy();
        }
        nCount = nNewCount;
        if (nIndex != nCount)
        {
            unsigned char* pTo = reinterpret_cast<unsigned char*>(&pData[nIndex]);
            unsigned char* pFrom = reinterpret_cast<unsigned char*>(&pData[nCount]);
            for (int k = 0; k < 8; ++k)
                pTo[k] = pFrom[k];
        }
    }
};
RefList_140F667E0* sub_0000000140F69AD0(RefList_140F667E0* pList, const ArrayView_140F667E0* pView);   // 0x0000000140F69AD0

struct Node_140F667E0
{
    char _unk0x00[0x70];
    Node_140F667E0** ppLinks;               // 0x70
    unsigned int nLinks;                    // 0x78

    void sub_0000000140F62670(RefList_140F667E0* pLinks);   // 0x0000000140F62670
    void sub_0000000140F627C0(RefList_140F667E0* pLinks);   // 0x0000000140F627C0
    void sub_0000000140F667E0();
};

// 0x0000000140F667E0
void Node_140F667E0::sub_0000000140F667E0()
{
    for (unsigned int i = 0; i < nLinks; ++i)
    {
        Node_140F667E0* pOther = ppLinks[i];
        if (!pOther)
            continue;
        for (unsigned int j = 0; j < pOther->nLinks; ++j)
        {
            if (pOther->ppLinks[j] == this)
            {
                RefList_140F667E0 tLinks;
                ArrayView_140F667E0 tView = { reinterpret_cast<RefCounted_140F667E0**>(pOther->ppLinks), pOther->nLinks };
                sub_0000000140F69AD0(&tLinks, &tView);
                tLinks.RemoveAt(j);
                pOther->sub_0000000140F627C0(&tLinks);
                break;
            }
        }
    }
    RefList_140F667E0 tEmpty;
    sub_0000000140F62670(&tEmpty);
}
