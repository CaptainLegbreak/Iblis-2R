struct ListNode;
void sub_00000001401F5700(ListNode* pNode);   // 0x00000001401F5700

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_1401F5E20
{
    Link_1401F5E20* pNext;                  // 0x00
    void* pPrevious;                        // 0x08

    __forceinline Link_1401F5E20() : pNext(nullptr), pPrevious(nullptr) {}
    __forceinline Link_1401F5E20* Previous()
    {
        if (((__int64)pPrevious & 1) || !pPrevious)
            return (Link_1401F5E20*)((__int64)pPrevious & ~(__int64)1);
        int nOffset = (int)(__int64)this - (int)(__int64)pNext->pPrevious;
        return (Link_1401F5E20*)((char*)pPrevious + nOffset);
    }
    __forceinline void Unlink()
    {
        if (pNext)
        {
            Previous()->pNext = pNext;
            pNext->pPrevious = pPrevious;
            pNext = nullptr;
            pPrevious = nullptr;
        }
    }
    __forceinline ~Link_1401F5E20() { Unlink(); }
};

struct List_1401F5E20
{
    int nLinkOffset;                        // 0x00
    Link_1401F5E20 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.pPrevious = (void*)((unsigned long long)&tLink | 1);
    }
    __forceinline List_1401F5E20()
    {
        nLinkOffset = 0xdddddddd;
        Terminate();
    }
    __forceinline ~List_1401F5E20() { sub_00000001401F5700(reinterpret_cast<ListNode*>(this));  }
};
#include <new>

struct ListArray_1401F5E20
{
    unsigned int nCount;                    // 0x00
    List_1401F5E20* pData;                  // 0x08
    unsigned int nCapacity;                 // 0x10

    void Reserve(unsigned int nNew);        // 0x00000001401F5380
    void SetCount(unsigned int nNew);
};

// Sets the number of lists: grows the array by 1.6 at least, builds the new lists, or destroys the dropped ones.
// 0x00000001401F5E20
void ListArray_1401F5E20::SetCount(unsigned int nNew)
{
    if (nNew > nCount)
    {
        if (nNew > nCapacity)
        {
            unsigned int nGrown = (unsigned int)((float)nCapacity * 1.6f);
            Reserve(nNew > nGrown ? nNew : nGrown);
        }
        for (unsigned int i = nCount; i < nNew; ++i)
            new (&pData[i]) List_1401F5E20;
    }
    else if (nNew < nCount)
    {
        for (unsigned int i = nNew; i < nCount; ++i)
            pData[i].~List_1401F5E20();
    }
    nCount = nNew;
}
