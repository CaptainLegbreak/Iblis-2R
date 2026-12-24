// Unlinks two nodes from each other: each gets a copy of its link list without the other one.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140EE2E80
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount; // 0x08
};
struct Array_140779330;
bool sub_0000000140779330(Array_140779330* pArray, unsigned int nCount);   // 0x0000000140779330
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray); // 0x0000000140778900

struct ArrayView_140EE24B0
{
    RefCounted_140EE2E80** pData; // 0x00
    unsigned int nCount;          // 0x08
};
struct RefList_140EE24B0
{
    RefCounted_140EE2E80** pData; // 0x00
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
    bool PushBack(RefCounted_140EE2E80* const& pItem)
    {
        const unsigned int nIndex = nCount;
        const unsigned int nNewCount = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewCapacity;
            if (nNewCount == 0)
                nNewCapacity = 8;
            else
                nNewCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nNewCapacity < nNewCount || !sub_0000000140779330((Array_140779330*)this, nNewCapacity))
                return false;
        }
        nCount = nNewCount;
        RefCounted_140EE2E80** pSlot = pData + nIndex;
        if (pSlot)
        {
            *pSlot = pItem;
            if (*pSlot)
                _InterlockedIncrement(&(*pSlot)->nRefCount);
        }
        return true;
    }

    void RemoveAt(unsigned int nIndex)
    {
        unsigned int nNewCount = nCount - 1;
        unsigned int nEnd = nIndex + 1;
        RefCounted_140EE2E80** pEnd = pData + nEnd;
        for (long long i = (int)(nIndex - nEnd); i < 0; ++i)
        {
            RefCounted_140EE2E80* pItem = pEnd[i];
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

struct Node_140EE2E80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool IsLinked();  // 0x38
    char unk0x08[0x68];
    Node_140EE2E80** ppLinks; // 0x70
    unsigned int nLinks;      // 0x78

    void sub_0000000140EDE490(RefList_140EE24B0* pLinks); // 0x0000000140EDE490
    void sub_0000000140EDE340(RefList_140EE24B0* pLinks); // 0x0000000140EDE340
    void sub_0000000140EE2E80(Node_140EE2E80* pOther);
};

// 0x0000000140EE2E80
void Node_140EE2E80::sub_0000000140EE2E80(Node_140EE2E80* pOther)
{
    if (!pOther->IsLinked())
        return;
    RefList_140EE24B0 tKept;
    for (unsigned int i = 0; i < nLinks; ++i)
    {
        if (ppLinks[i] != pOther)
            tKept.PushBack(reinterpret_cast<RefCounted_140EE2E80* const&>(ppLinks[i]));
    }
    {
        ArrayView_140EE24B0 tView = {reinterpret_cast<RefCounted_140EE2E80**>(pOther->ppLinks), pOther->nLinks};
        RefList_140EE24B0 tLinks;
        sub_0000000140EE57A0(&tLinks, &tView);
        for (unsigned int j = 0; j < tLinks.nCount; ++j)
        {
            if (tLinks.pData[j] == reinterpret_cast<RefCounted_140EE2E80*>(this))
            {
                tLinks.RemoveAt(j);
                pOther->sub_0000000140EDE340(&tLinks);
                break;
            }
        }
    }
    sub_0000000140EDE490(&tKept);
}
