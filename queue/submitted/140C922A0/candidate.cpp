// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_14006ADF0;
struct Message_000000014071C5F0;
struct Message_14071AD10;
void sub_000000014071AD10(Message_14071AD10* pMessage);   // 0x000000014071AD10
extern const char g_0000000141749DB0[];   // 0x0000000141749DB0
struct Message_000000014071C5F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_000000014071C5F0& from);   // 0x000000014071C5F0
};

// The generated message.
struct Msg_140C922A0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    void* pField20;                         // 0x20
    void* pField28;                         // 0x28
    void* pField30;                         // 0x30
    void* pField38;                         // 0x38
    void* pField40;                         // 0x40
    void* pField48;                         // 0x48
    void* pField50;                         // 0x50
    void* pField58;                         // 0x58
    void* pField60;                         // 0x60
    void* pField68;                         // 0x68
    void* pField70;                         // 0x70
    void* pField78;                         // 0x78
    void* pField80;                         // 0x80
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        pField30 = 0;
        pField38 = 0;
        pField40 = 0;
        pField48 = 0;
        pField50 = 0;
        pField58 = 0;
        pField60 = 0;
        pField68 = 0;
        pField70 = 0;
        pField78 = 0;
        pField80 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C922A0& from)
    {
        ((Message_000000014071C5F0*)this)->MergeFrom((const Message_000000014071C5F0&)from);
    }
    Msg_140C922A0(const Msg_140C922A0& from) : pVtbl(g_0000000141749DB0), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C922A0& operator=(const Msg_140C922A0& from)
    {
        if (&from != this)
        {
            ((Message_000000014071C5F0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C922A0
{
    Msg_140C922A0 tMessage;                        // 0x00
    int nInUse;                             // 0x88
    Element_140C922A0(const Element_140C922A0& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C922A0& operator=(const Element_140C922A0& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C922A0() { sub_000000014071AD10((Message_14071AD10*)this); }
};

struct Array_14006ADF0
{
    void sub_000000014006ADF0(unsigned long long nNewSize);   // 0x000000014006ADF0
};

struct Vector_140C922A0
{
    Element_140C922A0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[18];          // 0x18

    Element_140C922A0* begin() { return pData; }
    Element_140C922A0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_14006ADF0*)this)->sub_000000014006ADF0(nNewSize); }
};

inline void Swap(Element_140C922A0& a, Element_140C922A0& b)
{
    Element_140C922A0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_000000014071C5F0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C922A0* pFirst, Element_140C922A0* pMiddle, Element_140C922A0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C922A0* pNext = pMiddle;;)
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

struct Ring_140C922A0
{
    void* p00;                              // 0x00
    Vector_140C922A0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0xB0
    unsigned long long nWrite;              // 0xB8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C922A0();
};

// 0x0000000140C922A0
void Ring_140C922A0::sub_0000000140C922A0()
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
