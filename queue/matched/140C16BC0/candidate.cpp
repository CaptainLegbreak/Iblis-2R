// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_140065A10;
struct Message_00000001406A6D00;
struct Message_1406A53E0;
void sub_00000001406A53E0(Message_1406A53E0* pMessage);   // 0x00000001406A53E0
extern const char g_000000014165C6A0[];   // 0x000000014165C6A0
struct Message_00000001406A6D00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001406A6D00& from);   // 0x00000001406A6D00
};

// The generated message.
struct Msg_140C16BC0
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
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C16BC0& from)
    {
        ((Message_00000001406A6D00*)this)->MergeFrom((const Message_00000001406A6D00&)from);
    }
    Msg_140C16BC0(const Msg_140C16BC0& from) : pVtbl(g_000000014165C6A0), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C16BC0& operator=(const Msg_140C16BC0& from)
    {
        if (&from != this)
        {
            ((Message_00000001406A6D00*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C16BC0
{
    Msg_140C16BC0 tMessage;                        // 0x00
    int nInUse;                             // 0x80
    Element_140C16BC0(const Element_140C16BC0& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C16BC0& operator=(const Element_140C16BC0& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C16BC0() { sub_00000001406A53E0((Message_1406A53E0*)this); }
};

struct Array_140065A10
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140065A10
};

struct Vector_140C16BC0
{
    Element_140C16BC0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[17];          // 0x18

    Element_140C16BC0* begin() { return pData; }
    Element_140C16BC0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140065A10*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C16BC0& a, Element_140C16BC0& b)
{
    Element_140C16BC0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406A6D00*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C16BC0* pFirst, Element_140C16BC0* pMiddle, Element_140C16BC0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C16BC0* pNext = pMiddle;;)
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

struct Ring_140C16BC0
{
    void* p00;                              // 0x00
    Vector_140C16BC0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0xA8
    unsigned long long nWrite;              // 0xB0

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C16BC0();
};

// 0x0000000140C16BC0
void Ring_140C16BC0::sub_0000000140C16BC0()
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
