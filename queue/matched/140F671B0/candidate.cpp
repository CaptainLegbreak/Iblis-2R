// Unlinks two nodes from each other: each gets a copy of its link list without the other one.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140F671B0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount; // 0x08
};
struct Array_1407EA450;
bool sub_00000001407EA450(Array_1407EA450* pArray, unsigned int nCount);   // 0x00000001407EA450
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray); // 0x00000001407E9A20

struct ArrayView_140F667E0
{
    RefCounted_140F671B0** pData; // 0x00
    unsigned int nCount;          // 0x08
};
struct RefList_140F667E0
{
    RefCounted_140F671B0** pData; // 0x00
    unsigned int nCount;          // 0x08
    unsigned int nCapacity;       // 0x0C

    RefList_140F667E0()
        : pData(nullptr), nCount(0), nCapacity(0)
    {
    }
    ~RefList_140F667E0()
    {
        sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(this));
    }
    bool PushBack(RefCounted_140F671B0* const& pItem)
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
            if (nNewCapacity < nNewCount || !sub_00000001407EA450((Array_1407EA450*)this, nNewCapacity))
                return false;
        }
        nCount = nNewCount;
        RefCounted_140F671B0** pSlot = pData + nIndex;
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
        RefCounted_140F671B0** pEnd = pData + nEnd;
        for (long long i = (int)(nIndex - nEnd); i < 0; ++i)
        {
            RefCounted_140F671B0* pItem = pEnd[i];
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
RefList_140F667E0* sub_0000000140F69AD0(RefList_140F667E0* pList, const ArrayView_140F667E0* pView);   // 0x0000000140F69AD0

struct Node_140F671B0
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
    Node_140F671B0** ppLinks; // 0x70
    unsigned int nLinks;      // 0x78

    void sub_0000000140F627C0(RefList_140F667E0* pLinks); // 0x0000000140F627C0
    void sub_0000000140F62670(RefList_140F667E0* pLinks); // 0x0000000140F62670
    void sub_0000000140F671B0(Node_140F671B0* pOther);
};

// 0x0000000140F671B0
void Node_140F671B0::sub_0000000140F671B0(Node_140F671B0* pOther)
{
    if (!pOther->IsLinked())
        return;
    RefList_140F667E0 tKept;
    for (unsigned int i = 0; i < nLinks; ++i)
    {
        if (ppLinks[i] != pOther)
            tKept.PushBack(reinterpret_cast<RefCounted_140F671B0* const&>(ppLinks[i]));
    }
    {
        ArrayView_140F667E0 tView = {reinterpret_cast<RefCounted_140F671B0**>(pOther->ppLinks), pOther->nLinks};
        RefList_140F667E0 tLinks;
        sub_0000000140F69AD0(&tLinks, &tView);
        for (unsigned int j = 0; j < tLinks.nCount; ++j)
        {
            if (tLinks.pData[j] == reinterpret_cast<RefCounted_140F671B0*>(this))
            {
                tLinks.RemoveAt(j);
                pOther->sub_0000000140F62670(&tLinks);
                break;
            }
        }
    }
    sub_0000000140F627C0(&tKept);
}
