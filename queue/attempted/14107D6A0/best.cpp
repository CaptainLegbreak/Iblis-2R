#include "D2R/Allocator.h"

struct Array_140064770
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140064770();   // 0x0000000140064770
};

struct Message_141204E00
{
    char ab00[0x60];                        // 0x00

    ~Message_141204E00();   // 0x0000000141204E00
};

struct Writer1402DD0C0
{
    char ab00[0x68];                        // 0x00
};
void sub_00000001402DD0C0(Writer1402DD0C0* pWriter);   // 0x00000001402DD0C0
extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// An output stream over a string buffer: the vbtable, the buffer, then the virtual base with the buffer it writes to.
struct StringStream_14107D6A0
{
    const int* pVbTable;                    // 0x00
    Writer1402DD0C0 tWriter;                // 0x08
    const void* pBaseVtbl;                  // 0x70
    Writer1402DD0C0* pBuf;                  // 0x78
    int nState;                             // 0x80

    ~StringStream_14107D6A0()
    {
        sub_00000001402DD0C0(&tWriter);
        *(const void**)((char*)this + pVbTable[1]) = g_0000000141645B18;
        pBaseVtbl = g_0000000141645A60;
    }
};

struct Node_14107D6A0
{
    Node_14107D6A0* pNext;                  // 0x00
    int nId;                                // 0x08
};

struct Iterator_14107D6A0
{
    Node_14107D6A0* pNode;                  // 0x00
    Node_14107D6A0** ppBucket;              // 0x08
    Node_14107D6A0** ppEnd;                 // 0x10

    Iterator_14107D6A0() {}
    Iterator_14107D6A0(Node_14107D6A0** pp, Node_14107D6A0** e) : pNode(*pp), ppBucket(pp), ppEnd(e) { Skip(); }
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
    Iterator_14107D6A0(decltype(nullptr)) : pNode(nullptr), ppBucket(nullptr), ppEnd(nullptr) {}
};

struct Table_14107D6A0
{
    unsigned long long nBuckets;            // 0x00
    Node_14107D6A0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    ~Table_14107D6A0();   // 0x0000000140077120
    Iterator_14107D6A0 Begin() { Iterator_14107D6A0 r; if (ppBuckets) r = Iterator_14107D6A0(ppBuckets, ppBuckets + nBuckets); else r.pNode = nullptr; return r; }
    Node_14107D6A0* Front() { return Begin().pNode; }
};

struct Interface_141DCCFC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Cancel(int nId);
};
extern Interface_141DCCFC0* g_0000000141DCCFC0;   // 0x0000000141DCCFC0

struct Session_14107D6A0
{
    Array_140064770 a00;                    // 0x000
    Array_140064770 a18;                    // 0x018
    Array_140064770 a30;                    // 0x030
    Array_140064770 a48;                    // 0x048
    Array_140064770 a60;                    // 0x060
    Array_140064770 a78;                    // 0x078
    Array_140064770 a90;                    // 0x090
    Array_140064770 aA8;                    // 0x0A8
    Message_141204E00 tMessage;             // 0x0C0
    StringStream_14107D6A0 tStream;         // 0x120
    Table_14107D6A0 tRequests;              // 0x1A8

    ~Session_14107D6A0()
    {
        while (tRequests.nCount)
        {
            Iterator_14107D6A0 it = tRequests.Begin();
            if (g_0000000141DCCFC0)
                g_0000000141DCCFC0->Cancel(it.pNode->nId);
        }
    }
};

struct Deleter_14107D6A0
{
    void operator()(Session_14107D6A0* pSession) const;
};

// Deletes a session: every request it still has outstanding is cancelled first.
// 0x000000014107D6A0
void Deleter_14107D6A0::operator()(Session_14107D6A0* pSession) const
{
    if (pSession)
    {
        pSession->~Session_14107D6A0();
        GetAllocator()->Free(pSession);
    }
}
