// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_1400776B0;
struct Message_00000001406B4570;
struct Message_1406B35F0;
void sub_00000001406B35F0(Message_1406B35F0* pMessage);   // 0x00000001406B35F0
extern const char g_000000014165E350[];   // 0x000000014165E350
struct Repeated_140C14350
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C14350() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
};

struct Message_00000001406B4570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001406B4570& from);   // 0x00000001406B4570
};

// The generated message.
struct Msg_140C14350
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    void* pField20;                         // 0x20
    Repeated_140C14350 aField28;                   // 0x28
    void* pField40;                         // 0x40
    void* pField48;                         // 0x48
    void* pField50;                         // 0x50
    void* pField58;                         // 0x58
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField40 = 0;
        pField48 = 0;
        pField50 = 0;
        pField58 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C14350& from)
    {
        ((Message_00000001406B4570*)this)->MergeFrom((const Message_00000001406B4570&)from);
    }
    Msg_140C14350(const Msg_140C14350& from) : pVtbl(g_000000014165E350), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C14350& operator=(const Msg_140C14350& from)
    {
        if (&from != this)
        {
            ((Message_00000001406B4570*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C14350
{
    Msg_140C14350 tMessage;                        // 0x00
    int nInUse;                             // 0x60
    Element_140C14350(const Element_140C14350& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C14350& operator=(const Element_140C14350& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C14350() { sub_00000001406B35F0((Message_1406B35F0*)this); }
};

struct Array_1400776B0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400776B0
};

struct Vector_140C14350
{
    Element_140C14350* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[13];          // 0x18

    Element_140C14350* begin() { return pData; }
    Element_140C14350* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_1400776B0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C14350& a, Element_140C14350& b)
{
    Element_140C14350 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406B4570*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C14350* pFirst, Element_140C14350* pMiddle, Element_140C14350* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C14350* pNext = pMiddle;;)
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

struct Ring_140C14350
{
    void* p00;                              // 0x00
    Vector_140C14350 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x88
    unsigned long long nWrite;              // 0x90

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C14350();
};

// 0x0000000140C14350
void Ring_140C14350::sub_0000000140C14350()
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
