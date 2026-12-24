struct ListNode;
void sub_00000001401F5180(ListNode* pNode);   // 0x00000001401F5180

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_1401F6180
{
    Link_1401F6180* pNext;                  // 0x00
    void* pPrevious;                        // 0x08

    __forceinline Link_1401F6180() : pNext(nullptr), pPrevious(nullptr) {}
};

struct List_1401F6180
{
    int nLinkOffset;                        // 0x00
    Link_1401F6180 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.pPrevious = (void*)((unsigned long long)&tLink | 1);
    }
    __forceinline List_1401F6180()
    {
        nLinkOffset = 0xdddddddd;
        Terminate();
    }
    __forceinline ~List_1401F6180() { sub_00000001401F5180(reinterpret_cast<ListNode*>(this)); }
};
#include <new>

struct ListArray_1401F6180
{
    unsigned int nCount;                    // 0x00
    List_1401F6180* pData;                  // 0x08
    unsigned int nCapacity;                 // 0x10

    void Reserve(unsigned int nNew);        // 0x00000001401F5920
    void SetCount(unsigned int nNew);
};

// Sets the number of lists: grows the array by 1.6 at least, builds the new lists, or destroys the dropped ones.
// 0x00000001401F6180
void ListArray_1401F6180::SetCount(unsigned int nNew)
{
    if (nNew > nCount)
    {
        if (nNew > nCapacity)
        {
            unsigned int nGrown = (unsigned int)((float)nCapacity * 1.6f);
            Reserve(nNew > nGrown ? nNew : nGrown);
        }
        for (unsigned int i = nCount; i < nNew; ++i)
            new (&pData[i]) List_1401F6180;
    }
    else if (nNew < nCount)
    {
        for (unsigned int i = nNew; i < nCount; ++i)
            pData[i].~List_1401F6180();
    }
    nCount = nNew;
}
