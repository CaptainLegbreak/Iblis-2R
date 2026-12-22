struct ListNode;
void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0
extern char g_0000000141723478[];   // 0x0000000141723478

// A link of an intrusive list: the previous link is tagged with bit 0 when it is the list's own.
struct Link_140239B60
{
    void* pNext;                            // 0x00
    unsigned long long nPrevious;           // 0x08

    __forceinline Link_140239B60() : pNext(nullptr), nPrevious(0) {}
};

struct List_140239B60
{
    int nLinkOffset;                        // 0x00
    Link_140239B60 tLink;                   // 0x08

    __forceinline void Terminate()
    {
        tLink.pNext = &tLink;
        tLink.nPrevious = (unsigned long long)&tLink | 1;
    }
    __forceinline List_140239B60()
    {
        nLinkOffset = 0xdddddddd;
        Terminate();
    }
    __forceinline void SetLinkOffset(int nOffset)
    {
        sub_000000014023A3B0(reinterpret_cast<ListNode*>(this));
        nLinkOffset = nOffset;
        Terminate();
    }
};

struct BucketArray_140239B60
{
    unsigned int nCount;                    // 0x00
    void* pData;                            // 0x08
    unsigned int nChunk;                    // 0x10

    __forceinline BucketArray_140239B60() : nCount(0), pData(nullptr), nChunk(0) {}
};

struct Table_140239B60
{
    const void* pVtbl;                      // 0x00
    List_140239B60 tList;                   // 0x08
    int nCount;                             // 0x20
    BucketArray_140239B60 tBuckets;         // 0x28
    int nMask;                              // 0x40
    int n44;                                // 0x44

    Table_140239B60();
};

// Constructor: an empty list, no buckets, then the list's link offset is set.
// 0x0000000140239B60
Table_140239B60::Table_140239B60() : pVtbl(g_0000000141723478)
{
    nCount = 0;
    tList.SetLinkOffset(0x18);
    nMask = -1;
    n44 = 0x2000;
}

