struct ListNode;
void sub_00000001401F5700(ListNode* pNode);   // 0x00000001401F5700
extern char g_0000000141637240[];   // 0x0000000141637240

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_1401F4EB0
{
    void* pNext;                            // 0x00
    unsigned long long nPrevious;           // 0x08

    __forceinline Link_1401F4EB0() : pNext(nullptr), nPrevious(0) {}
};

struct List_1401F4EB0
{
    int nLinkOffset;                        // 0x00
    Link_1401F4EB0 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.nPrevious = (unsigned long long)&tLink | 1;
    }
    __forceinline List_1401F4EB0()
    {
        nLinkOffset = 0xdddddddd;
        Terminate();
    }
    __forceinline void SetLinkOffset(int nOffset)
    {
        sub_00000001401F5700(reinterpret_cast<ListNode*>(this));
        nLinkOffset = nOffset;
        Terminate();
    }
};

struct BucketArray_1401F4EB0
{
    unsigned int nCount;                    // 0x00
    void* pData;                            // 0x08
    unsigned int nChunk;                    // 0x10

    __forceinline BucketArray_1401F4EB0() : nCount(0), pData(nullptr), nChunk(0) {}
};

struct Table_1401F4EB0
{
    const void* pVtbl;                      // 0x00
    List_1401F4EB0 tList;                   // 0x08
    int nCount;                             // 0x20
    BucketArray_1401F4EB0 tBuckets;         // 0x28
    int nMask;                              // 0x40
    int n44;                                // 0x44

    Table_1401F4EB0();
};

// Constructor: an empty list, no buckets, then the list's link offset is set.
// 0x00000001401F4EB0
Table_1401F4EB0::Table_1401F4EB0() : pVtbl(g_0000000141637240)
{
    nCount = 0;
    tList.SetLinkOffset(0x18);
    nMask = -1;
    n44 = 0x2000;
}

