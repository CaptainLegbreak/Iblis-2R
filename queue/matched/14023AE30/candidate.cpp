struct ListNode;
void sub_0000000140239E30(ListNode* pNode);   // 0x0000000140239E30

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_14023AE30
{
    Link_14023AE30* pNext;                  // 0x00
    void* pPrevious;                        // 0x08

    __forceinline Link_14023AE30() : pNext(nullptr), pPrevious(nullptr) {}
};

struct List_14023AE30
{
    int nLinkOffset;                        // 0x00
    Link_14023AE30 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.pPrevious = (void*)((unsigned long long)&tLink | 1);
    }
    __forceinline List_14023AE30()
    {
        nLinkOffset = 0xdddddddd;
        Terminate();
    }
    __forceinline ~List_14023AE30() { sub_0000000140239E30(reinterpret_cast<ListNode*>(this)); }
};
#include <new>

struct ListArray_14023AE30
{
    unsigned int nCount;                    // 0x00
    List_14023AE30* pData;                  // 0x08
    unsigned int nCapacity;                 // 0x10

    void Reserve(unsigned int nNew);        // 0x000000014023A5D0
    void SetCount(unsigned int nNew);
};

// Sets the number of lists: grows the array by 1.6 at least, builds the new lists, or destroys the dropped ones.
// 0x000000014023AE30
void ListArray_14023AE30::SetCount(unsigned int nNew)
{
    if (nNew > nCount)
    {
        if (nNew > nCapacity)
        {
            unsigned int nGrown = (unsigned int)((float)nCapacity * 1.6f);
            Reserve(nNew > nGrown ? nNew : nGrown);
        }
        for (unsigned int i = nCount; i < nNew; ++i)
            new (&pData[i]) List_14023AE30;
    }
    else if (nNew < nCount)
    {
        for (unsigned int i = nNew; i < nCount; ++i)
            pData[i].~List_14023AE30();
    }
    nCount = nNew;
}
