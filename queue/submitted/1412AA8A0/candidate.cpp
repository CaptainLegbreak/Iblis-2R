// iblis: std:c++17
// Asks a source (a tagged pointer: low bit set means it points at the real one) to fill a temporary lite protobuf
// message and discards that message, and tells the listener the update's key when the owner's items accept it.
#include <string.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_000000014170DFC0[];   // 0x000000014170DFC0

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412AA8A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412AA8A0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412AA8A0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct MessageLite_1412AA8A0
{
    const void* pVtbl;                      // 0x00
    MessageLite_1412AA8A0(const void* pTable) : pVtbl(pTable) {}
    ~MessageLite_1412AA8A0() { pVtbl = g_000000014167F0C8; }
};
struct Message_1412AA8A0 : MessageLite_1412AA8A0
{
    LiteString_1412AA8A0 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_1412AA8A0() : MessageLite_1412AA8A0(g_000000014170DFC0)
    {
        SharedCtor();
    }
    ~Message_1412AA8A0()
    {
        pVtbl = (const char*)g_000000014170DFC0;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
};

struct Source_1412AA8A0
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_1412AA8A0* pMessage);
};

struct SourceRef_1412AA8A0
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_1412AA8A0* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_1412AA8A0*>(nTagged & ~1ull);
        return reinterpret_cast<Source_1412AA8A0*>(const_cast<SourceRef_1412AA8A0*>(this));
    }
};

struct Text_1412AA8A0
{
    const char* pData;                      // 0x00
    int nSize;               // 0x08
};
// A generated message's repeated text field: an array of pointers.
struct Iterator_1412AA8A0
{
    Text_1412AA8A0* const* pp;

    Iterator_1412AA8A0(Text_1412AA8A0* const* p) : pp(p) {}
    const Text_1412AA8A0& operator*() const { return **pp; }
    Iterator_1412AA8A0& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_1412AA8A0& tOther) const { return pp != tOther.pp; }
};
struct Field_1412AA8A0
{
    Text_1412AA8A0** ppItems;               // 0x00
    int nItems;                             // 0x08

    Iterator_1412AA8A0 begin() const { return Iterator_1412AA8A0(ppItems); }
    Iterator_1412AA8A0 end() const { return Iterator_1412AA8A0(ppItems + nItems); }
};
struct Update_1412AA8A0
{
    char unk0x00[0x38];
    Field_1412AA8A0 tMessages;              // 0x38
};
// One waiting message; its characters follow it.
struct Item_1413227B0
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
    long long nTime;                        // 0x10
    void* pData;                            // 0x18
    char aBuffer[1];                        // 0x20
};
struct Source_141321F90
{
    virtual void Slot0();
    virtual Item_1413227B0* Acquire(unsigned long long nSize);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(long long* pTime);
struct List_141321B80;
struct Node_141321B80;
extern char g_0000000141DCE2B0[];   // 0x0000000141DCE2B0
void sub_0000000141321B80(List_141321B80* pList, Node_141321B80* pNode);   // 0x0000000141321B80

// Copies up to 0x10000 characters and puts them, with the time, in the queue.
inline void Stamp(Item_1413227B0* pItem) { long long nTime; GetSystemTimeAsFileTime(&nTime); pItem->nTime = nTime; }
inline void Append(Item_1413227B0* pItem) { sub_0000000141321B80(reinterpret_cast<List_141321B80*>(g_0000000141DCE2B0), reinterpret_cast<Node_141321B80*>(pItem)); }
inline void Queue_1412AA8A0(const void* pData, unsigned int nSize)
{
    unsigned long long nLength = nSize;
    if (nSize > 0x10000)
        return;
    Item_1413227B0* pItem = g_0000000141D21388->Acquire(nLength + 0x20);
    if (!pItem)
        return;
    pItem->nSize = nSize;
    pItem->pData = pItem->aBuffer;
    pItem->p00 = nullptr;
    Stamp(pItem);
    memcpy(pItem->aBuffer, pData, nSize);
    Append(pItem);
}

struct Status_1412AA8A0 { void* p; Status_1412AA8A0() : p(nullptr) {} };
inline void Answer2(const SourceRef_1412AA8A0& r, Status_1412AA8A0* pStatus, const Message_1412AA8A0& t) { r.Get()->Fill(&pStatus->p, (Message_1412AA8A0*)&t); }
struct Owner_1412AA8A0
{
    char aUnknown00[0x50];
    void* pListener;                        // 0x50

    void sub_00000001412AA8A0(const Update_1412AA8A0& tFrom, const SourceRef_1412AA8A0& tSource);
};

// Answers the update with an empty message, then queues each of its texts when somebody listens.
// 0x00000001412AA8A0
void Owner_1412AA8A0::sub_00000001412AA8A0(const Update_1412AA8A0& tFrom, const SourceRef_1412AA8A0& tSource)
{
    // non-original: the message in a slot of its own, destroyed by hand; the original probably had it as a temporary
    union Slot { Message_1412AA8A0 tMessage; Slot() {} ~Slot() {} } tSlot; new (&tSlot.tMessage) Message_1412AA8A0(); Status_1412AA8A0 tStatus; Answer2(tSource, &tStatus, tSlot.tMessage); tSlot.tMessage.~Message_1412AA8A0();
    if (pListener)
    {
        for (const Text_1412AA8A0& t : tFrom.tMessages)
            Queue_1412AA8A0(t.pData, (unsigned int)t.nSize);
    }
}
