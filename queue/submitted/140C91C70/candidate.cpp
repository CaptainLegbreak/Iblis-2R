// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Message_14072BD90;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_000000014072BD90(Message_14072BD90* pMessage);   // 0x000000014072BD90
extern const char g_000000014174C1A0[];   // 0x000000014174C1A0
struct Message_000000014072C800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_000000014072C800& from);   // 0x000000014072C800
};

// The generated message.
struct Msg_140C91C70
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    void* pField20;                         // 0x20
    void* pField28;                         // 0x28
    void* pField30;                         // 0x30
    int nField38;                           // 0x38
    int nField3C;                           // 0x3C
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        pField30 = 0;
        nField38 = 0;
        nField3C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C91C70& from)
    {
        ((Message_000000014072C800*)this)->MergeFrom((const Message_000000014072C800&)from);
    }
    Msg_140C91C70(const Msg_140C91C70& from) : pVtbl(g_000000014174C1A0), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C91C70& operator=(const Msg_140C91C70& from)
    {
        if (&from != this)
        {
            ((Message_000000014072C800*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C91C70
{
    Msg_140C91C70 tMessage;                 // 0x00
    int nInUse;                             // 0x40
    Element_140C91C70(const Element_140C91C70& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C91C70& operator=(const Element_140C91C70& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C91C70() { sub_000000014072BD90((Message_14072BD90*)this); }
};

struct Array_400A3710
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400A3710
};

struct Vector_140C91C70
{
    Element_140C91C70* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[9];          // 0x18

    Element_140C91C70* begin() { return pData; }
    Element_140C91C70* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_400A3710*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C91C70& a, Element_140C91C70& b)
{
    Element_140C91C70 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_000000014072C800*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C91C70* pFirst, Element_140C91C70* pMiddle, Element_140C91C70* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C91C70* pNext = pMiddle;;)
        {
            Swap(*pFirst, *pNext);
            ++pFirst;
            ++pNext;
            if (pFirst == pMiddle)
            {
                if (pNext == pLast)
                    break;
                pMiddle = pNext;
            }
            else if (pNext == pLast)
                pNext = pMiddle;
        }
    }
}

struct Ring_140C91C70
{
    void* p00;                              // 0x00
    Vector_140C91C70 aSlots;                // 0x08
    unsigned long long nRead;               // 0x68
    unsigned long long nWrite;              // 0x70

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C91C70();
};

// 0x0000000140C91C70
void Ring_140C91C70::sub_0000000140C91C70()
{
    nWrite = Next(nWrite);
    if (nWrite == nRead || aSlots.pData[nWrite].nInUse != 0)
    {
        Rotate(aSlots.begin(), aSlots.begin() + nRead, aSlots.end());
        nRead = 0;
        nWrite = aSlots.nSize;
        unsigned long long nNew = aSlots.nSize ? aSlots.nSize * 2 : 1;
        if (nNew == 0)
            nNew = 1;
        aSlots.resize(nNew);
    }
}
