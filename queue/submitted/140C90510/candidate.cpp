// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Array_140086470;
struct Message_0000000140724270;
struct Message_140D74B80;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140D74B80(Message_140D74B80* pMessage);   // 0x0000000140D74B80
extern const char g_00000001417A5C38[];   // 0x00000001417A5C38
struct Repeated_140C90510
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C90510() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
};

struct Message_0000000140724270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140724270& from);   // 0x0000000140D754D0
};

// The generated message.
struct Msg_140C90510
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    Repeated_140C90510 aField20;            // 0x20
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
    void MergeFrom(const Msg_140C90510& from)
    {
        ((Message_0000000140724270*)this)->MergeFrom((const Message_0000000140724270&)from);
    }
    Msg_140C90510(const Msg_140C90510& from) : pVtbl(g_00000001417A5C38), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C90510& operator=(const Msg_140C90510& from)
    {
        if (&from != this)
        {
            ((Message_0000000140724270*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C90510
{
    Msg_140C90510 tMessage;                        // 0x00
    int nInUse;                             // 0x58
    Element_140C90510(const Element_140C90510& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C90510& operator=(const Element_140C90510& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C90510() { sub_0000000140D74B80((Message_140D74B80*)this); }
};

struct Array_140086470
{
    void sub_0000000140C94550(unsigned long long nNewSize);   // 0x0000000140C94550
};

struct Vector_140C90510
{
    Element_140C90510* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[12];          // 0x18

    Element_140C90510* begin() { return pData; }
    Element_140C90510* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140086470*)this)->sub_0000000140C94550(nNewSize); }
};

inline void Swap(Element_140C90510& a, Element_140C90510& b)
{
    Element_140C90510 tTemp(a);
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
inline void Rotate(Element_140C90510* pFirst, Element_140C90510* pMiddle, Element_140C90510* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C90510* pNext = pMiddle;;)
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

struct Ring_140C90510
{
    void* p00;                              // 0x00
    Vector_140C90510 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x80
    unsigned long long nWrite;              // 0x88

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C90510();
};

// 0x0000000140C90510
void Ring_140C90510::sub_0000000140C90510()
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
