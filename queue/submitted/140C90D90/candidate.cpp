// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_1400D4B00;
struct Message_000000014072EDD0;
struct Message_14072DD50;
void sub_000000014072DD50(Message_14072DD50* pMessage);   // 0x000000014072DD50
extern const char g_000000014174C638[];   // 0x000000014174C638
struct Repeated_140C90D90
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C90D90() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
};

struct Message_000000014072EDD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void sub_000000014072EDD0(const Message_000000014072EDD0& from);   // 0x000000014072EDD0
};

// The generated message.
struct Msg_140C90D90
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    Repeated_140C90D90 aField20;            // 0x20
    void* pField38;                         // 0x38
    void* pField40;                         // 0x40
    void* pField48;                         // 0x48
    void* pField50;                         // 0x50
    void* pField58;                         // 0x58
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField38 = 0;
        pField40 = 0;
        pField48 = 0;
        pField50 = 0;
        pField58 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void sub_000000014072EDD0(const Msg_140C90D90& from)
    {
        ((Message_000000014072EDD0*)this)->sub_000000014072EDD0((const Message_000000014072EDD0&)from);
    }
    Msg_140C90D90(const Msg_140C90D90& from) : pVtbl(g_000000014174C638), pMetadata(0)
    {
        SharedCtor();
        sub_000000014072EDD0(from);
    }
    Msg_140C90D90& operator=(const Msg_140C90D90& from)
    {
        if (&from != this)
        {
            ((Message_000000014072EDD0*)this)->Clear();
            sub_000000014072EDD0(from);
        }
        return *this;
    }
};

struct Element_140C90D90
{
    Msg_140C90D90 tMessage;                        // 0x00
    int nInUse;                             // 0x60
    Element_140C90D90(const Element_140C90D90& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C90D90& operator=(const Element_140C90D90& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C90D90() { sub_000000014072DD50((Message_14072DD50*)this); }
};

struct Array_1400D4B00
{
    void sub_00000001400D4B00(unsigned long long nNewSize);   // 0x00000001400D4B00
};

struct Vector_140C90D90
{
    Element_140C90D90* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[13];          // 0x18

    Element_140C90D90* begin() { return pData; }
    Element_140C90D90* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_1400D4B00*)this)->sub_00000001400D4B00(nNewSize); }
};

inline void Swap(Element_140C90D90& a, Element_140C90D90& b)
{
    Element_140C90D90 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_000000014072EDD0*)&b.tMessage)->Clear();
        b.tMessage.sub_000000014072EDD0(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C90D90* pFirst, Element_140C90D90* pMiddle, Element_140C90D90* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C90D90* pNext = pMiddle;;)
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

struct Ring_140C90D90
{
    void* p00;                              // 0x00
    Vector_140C90D90 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x88
    unsigned long long nWrite;              // 0x90

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C90D90();
};

// 0x0000000140C90D90
void Ring_140C90D90::sub_0000000140C90D90()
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
