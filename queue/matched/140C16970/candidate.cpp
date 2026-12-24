// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_1400657C0;
struct Message_00000001406AC8F0;
struct Message_1406AB010;
void sub_00000001406AB010(Message_1406AB010* pMessage);   // 0x00000001406AB010
extern char g_000000014165D1D0[];   // 0x000000014165D1D0
struct Message_00000001406AC8F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001406AC8F0& from);   // 0x00000001406AC8F0
};

// The generated message.
struct Msg_140C16970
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
    void MergeFrom(const Msg_140C16970& from)
    {
        ((Message_00000001406AC8F0*)this)->MergeFrom((const Message_00000001406AC8F0&)from);
    }
    Msg_140C16970(const Msg_140C16970& from) : pVtbl(g_000000014165D1D0), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C16970& operator=(const Msg_140C16970& from)
    {
        if (&from != this)
        {
            ((Message_00000001406AC8F0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C16970
{
    Msg_140C16970 tMessage;                        // 0x00
    int nInUse;                             // 0x88
    Element_140C16970(const Element_140C16970& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C16970& operator=(const Element_140C16970& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C16970() { sub_00000001406AB010((Message_1406AB010*)this); }
};

struct Array_1400657C0
{
    void sub_00000001400657C0(unsigned long long nNewSize);   // 0x00000001400657C0
};

struct Vector_140C16970
{
    Element_140C16970* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[18];          // 0x18

    Element_140C16970* begin() { return pData; }
    Element_140C16970* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_1400657C0*)this)->sub_00000001400657C0(nNewSize); }
};

inline void Swap(Element_140C16970& a, Element_140C16970& b)
{
    Element_140C16970 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406AC8F0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C16970* pFirst, Element_140C16970* pMiddle, Element_140C16970* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C16970* pNext = pMiddle;;)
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

struct Ring_140C16970
{
    void* p00;                              // 0x00
    Vector_140C16970 aSlots;                       // 0x08
    unsigned long long nRead;               // 0xB0
    unsigned long long nWrite;              // 0xB8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C16970();
};

// 0x0000000140C16970
void Ring_140C16970::sub_0000000140C16970()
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
