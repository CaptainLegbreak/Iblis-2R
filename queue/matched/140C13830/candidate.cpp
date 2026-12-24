// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Message_1406C6E70;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001406C6E70(Message_1406C6E70* pMessage);   // 0x00000001406C6E70
extern void* g_0000000141660C08[];   // 0x0000000141660C08
struct Repeated_140C13830
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C13830() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
};

struct Message_00000001406C7910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001406C7910& from);   // 0x00000001406C7910
};

// The generated message.
struct Msg_140C13830
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    void* pField20;                         // 0x20
    Repeated_140C13830 aField28;            // 0x28
    void* pField40;                         // 0x40
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField40 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C13830& from)
    {
        ((Message_00000001406C7910*)this)->MergeFrom((const Message_00000001406C7910&)from);
    }
    Msg_140C13830(const Msg_140C13830& from) : pVtbl(g_0000000141660C08), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C13830& operator=(const Msg_140C13830& from)
    {
        if (&from != this)
        {
            ((Message_00000001406C7910*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C13830
{
    Msg_140C13830 tMessage;                 // 0x00
    int nInUse;                             // 0x48
    Element_140C13830(const Element_140C13830& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C13830& operator=(const Element_140C13830& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C13830() { sub_00000001406C6E70((Message_1406C6E70*)this); }
};

struct Array_401449B0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014011F5B0
};

struct Vector_140C13830
{
    Element_140C13830* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[40];          // 0x18

    Element_140C13830* begin() { return pData; }
    Element_140C13830* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_401449B0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C13830& a, Element_140C13830& b)
{
    Element_140C13830 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406C7910*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C13830* pFirst, Element_140C13830* pMiddle, Element_140C13830* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C13830* pNext = pMiddle;;)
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

struct Ring_140C13830
{
    void* p00;                              // 0x00
    Vector_140C13830 aSlots;                // 0x08
    unsigned long long nRead;               // 0x160
    unsigned long long nWrite;              // 0x168

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C13830();
};

// 0x0000000140C13830
void Ring_140C13830::sub_0000000140C13830()
{
    nWrite = Next(nWrite);
    if (nWrite == nRead || aSlots.pData[nWrite].nInUse != 0)
    {
        Rotate(aSlots.begin(), aSlots.begin() + nRead, aSlots.end());
        nRead = 0;
        nWrite = aSlots.nSize;
        unsigned long long nNew = aSlots.nSize == 0 ? 1 : aSlots.nSize * 2;
        if (nNew != 0)
            aSlots.resize(nNew);
        else
            aSlots.resize(4);
    }
}
