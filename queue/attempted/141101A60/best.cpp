#include "D2R/Allocator.h"

struct Array_140069CC0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140069CC0();   // 0x0000000140069CC0
};

struct Message_141289950
{
    char ab00[0x60];                        // 0x00

    ~Message_141289950();   // 0x0000000141289950
};

struct Writer1403265B0
{
    char ab00[0x68];                        // 0x00
};
void sub_00000001403265B0(Writer1403265B0* pWriter);   // 0x00000001403265B0
extern const char g_0000000141732110[];   // 0x0000000141732110
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// An output stream over a string buffer: the vbtable, the buffer, then the virtual base with the buffer it writes to.
struct StringStream_141101A60
{
    const int* pVbTable;                    // 0x00
    Writer1403265B0 tWriter;                // 0x08
    const void* pBaseVtbl;                  // 0x70
    Writer1403265B0* pBuf;                  // 0x78
    int nState;                             // 0x80

    ~StringStream_141101A60()
    {
        sub_00000001403265B0(&tWriter);
        *(const void**)((char*)this + pVbTable[1]) = g_0000000141732110;
        pBaseVtbl = g_00000001417320E0;
    }
};

struct Node_141101A60
{
    Node_141101A60* pNext;                  // 0x00
    int nId;                                // 0x08
};

struct Iterator_141101A60
{
    Node_141101A60* pNode;                  // 0x00
    Node_141101A60** ppBucket;              // 0x08
    Node_141101A60** ppEnd;                 // 0x10

    Iterator_141101A60() {}
    Iterator_141101A60(Node_141101A60** pp, Node_141101A60** e) : pNode(*pp), ppBucket(pp), ppEnd(e) { Skip(); }
    void Skip()
    {
        if (!pNode)
        {
            while (++ppBucket < ppEnd)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
    Iterator_141101A60(decltype(nullptr)) : pNode(nullptr), ppBucket(nullptr), ppEnd(nullptr) {}
};

struct Table_141101A60
{
    unsigned long long nBuckets;            // 0x00
    Node_141101A60** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    ~Table_141101A60();   // 0x0000000140085E30
    Iterator_141101A60 Begin() { Iterator_141101A60 r; if (ppBuckets) r = Iterator_141101A60(ppBuckets, ppBuckets + nBuckets); else r.pNode = nullptr; return r; }
    Node_141101A60* Front() { return Begin().pNode; }
};

struct Interface_141EBC390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Cancel(int nId);
};
extern Interface_141EBC390* g_0000000141EBC390;   // 0x0000000141EBC390

struct Session_141101A60
{
    Array_140069CC0 a00;                    // 0x000
    Array_140069CC0 a18;                    // 0x018
    Array_140069CC0 a30;                    // 0x030
    Array_140069CC0 a48;                    // 0x048
    Array_140069CC0 a60;                    // 0x060
    Array_140069CC0 a78;                    // 0x078
    Array_140069CC0 a90;                    // 0x090
    Array_140069CC0 aA8;                    // 0x0A8
    Message_141289950 tMessage;             // 0x0C0
    StringStream_141101A60 tStream;         // 0x120
    Table_141101A60 tRequests;              // 0x1A8

    ~Session_141101A60()
    {
        while (tRequests.nCount)
        {
            Iterator_141101A60 it = tRequests.Begin();
            if (g_0000000141EBC390)
                g_0000000141EBC390->Cancel(it.pNode->nId);
        }
    }
};

struct Deleter_141101A60
{
    void operator()(Session_141101A60* pSession) const;
};

// Deletes a session: every request it still has outstanding is cancelled first.
// 0x0000000141101A60
void Deleter_141101A60::operator()(Session_141101A60* pSession) const
{
    if (pSession)
    {
        pSession->~Session_141101A60();
        GetAllocator()->Free(pSession);
    }
}
