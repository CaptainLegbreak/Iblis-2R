// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_140086470;
struct Message_0000000140724270;
struct Message_1407284A0;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001407284A0(Message_1407284A0* pMessage);   // 0x00000001407284A0
extern const char g_000000014174B8E8[];   // 0x000000014174B8E8
struct Repeated_140C90730
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C90730() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
};

struct Message_0000000140724270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140724270& from);   // 0x0000000140729160
};

// The generated message.
struct Msg_140C90730
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    Repeated_140C90730 aField20;            // 0x20
    void* pField38;                         // 0x38
    void* pField40;                         // 0x40
    void* pField48;                         // 0x48
    void* pField50;                         // 0x50
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField38 = 0;
        pField40 = 0;
        pField48 = 0;
        pField50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C90730& from)
    {
        ((Message_0000000140724270*)this)->MergeFrom((const Message_0000000140724270&)from);
    }
    Msg_140C90730(const Msg_140C90730& from) : pVtbl(g_000000014174B8E8), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C90730& operator=(const Msg_140C90730& from)
    {
        if (&from != this)
        {
            ((Message_0000000140724270*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C90730
{
    Msg_140C90730 tMessage;                        // 0x00
    int nInUse;                             // 0x58
    Element_140C90730(const Element_140C90730& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C90730& operator=(const Element_140C90730& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C90730() { sub_00000001407284A0((Message_1407284A0*)this); }
};

struct Array_140086470
{
    void sub_00000001400866D0(unsigned long long nNewSize);   // 0x00000001400866D0
};

struct Vector_140C90730
{
    Element_140C90730* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[12];          // 0x18

    Element_140C90730* begin() { return pData; }
    Element_140C90730* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140086470*)this)->sub_00000001400866D0(nNewSize); }
};

inline void Swap(Element_140C90730& a, Element_140C90730& b)
{
    Element_140C90730 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140724270*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C90730* pFirst, Element_140C90730* pMiddle, Element_140C90730* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C90730* pNext = pMiddle;;)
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

struct Ring_140C90730
{
    void* p00;                              // 0x00
    Vector_140C90730 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x80
    unsigned long long nWrite;              // 0x88

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C90730();
};

// 0x0000000140C90730
void Ring_140C90730::sub_0000000140C90730()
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
