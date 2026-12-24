// Unlinks a node from every node it links to: each linked node gets a copy of its own link list with this node removed
// (the removed reference released, the last one moved into its slot), then this node's own list is set empty.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140EE2CC0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount; // 0x08
};
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray); // 0x0000000140778900

struct ArrayView_140EE24B0
{
    RefCounted_140EE2CC0** pData; // 0x00
    unsigned int nCount;          // 0x08
};
struct RefList_140EE24B0
{
    RefCounted_140EE2CC0** pData; // 0x00
    unsigned int nCount;          // 0x08
    unsigned int nCapacity;       // 0x0C

    RefList_140EE24B0()
        : pData(nullptr), nCount(0), nCapacity(0)
    {
    }
    ~RefList_140EE24B0()
    {
        sub_0000000140778900(reinterpret_cast<RefArray_140778900*>(this));
    }
    void RemoveAt(unsigned int nIndex)
    {
        unsigned int nNewCount = nCount - 1;
        unsigned int nEnd = nIndex + 1;
        RefCounted_140EE2CC0** pEnd = pData + nEnd;
        for (long long i = (int)(nIndex - nEnd); i < 0; ++i)
        {
            RefCounted_140EE2CC0* pItem = pEnd[i];
            if (pItem && ((*(std::atomic<int>*)(&pItem->nRefCount))--) == 1)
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
RefList_140EE24B0* sub_0000000140EE57A0(RefList_140EE24B0* pList, const ArrayView_140EE24B0* pView);   // 0x0000000140EE57A0

struct Node_140EE2CC0
{
    char _unk0x00[0x70];
    Node_140EE2CC0** ppLinks; // 0x70
    unsigned int nLinks;      // 0x78

    void sub_0000000140EDE490(RefList_140EE24B0* pLinks); // 0x0000000140EDE490
    void sub_0000000140EDE340(RefList_140EE24B0* pLinks); // 0x0000000140EDE340
    void sub_0000000140EE2CC0();
};

// 0x0000000140EE2CC0
void Node_140EE2CC0::sub_0000000140EE2CC0()
{
    for (unsigned int i = 0; i < nLinks; ++i)
    {
        Node_140EE2CC0* pOtherLocal = ppLinks[i];
        Node_140EE2CC0*& pOther = pOtherLocal;
        if (!pOther)
            continue;
        for (unsigned int j = 0; j < pOther->nLinks; ++j)
        {
            if (pOther->ppLinks[j] == this)
            {
                RefList_140EE24B0 tLinks;
                ArrayView_140EE24B0 tView = {reinterpret_cast<RefCounted_140EE2CC0**>(pOther->ppLinks), pOther->nLinks};
                sub_0000000140EE57A0(&tLinks, &tView);
                tLinks.RemoveAt(j);
                pOther->sub_0000000140EDE340(&tLinks);
                break;
            }
        }
    }
    RefList_140EE24B0 tEmpty;
    sub_0000000140EDE490(&tEmpty);
}
