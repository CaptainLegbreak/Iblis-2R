// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C125F0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Default;
extern void* TradeTransactionCompleted_default_instance_;   // 0x0000000141CFC6D0
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
struct Array_1406B4820;
__declspec(noalias) void sub_00000001406B4820(Array_1406B4820* pField);   // 0x00000001406B4820
extern const void* g_00000001416B9DD0[];   // 0x00000001416B9DD0
struct Repeated_140C125F0
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C125F0() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
    ~Repeated_140C125F0() { sub_00000001406B4820((Array_1406B4820*)this); }
};

struct Metadata_140C125F0
{
    void* p;                                // 0x00

    Metadata_140C125F0(int) : p(0) {}
    ~Metadata_140C125F0() { sub_0000000140A02FE0(this); }
};

struct Message_0000000140CFA700
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140CFA700& from);   // 0x0000000140CFA700
};

// The generated message.
struct Msg_140C125F0
{
    const void* pVtbl;                      // 0x00
    Metadata_140C125F0 pMetadata;                 // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C125F0* pField18;                  // 0x18
    Repeated_140C125F0 aField20;            // 0x20
    Repeated_140C125F0 aField38;            // 0x38
    unsigned long long nField50;            // 0x50
    unsigned long long nField58;            // 0x58
    Deletable_140C125F0* pField60;                  // 0x60
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        nField50 = 0;
        nField58 = 0;
        pField60 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C125F0& from)
    {
        ((Message_0000000140CFA700*)this)->MergeFrom((const Message_0000000140CFA700&)from);
    }
    Msg_140C125F0(const Msg_140C125F0& from) : pVtbl(g_00000001416B9DD0), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C125F0& operator=(const Msg_140C125F0& from)
    {
        if (&from != this)
        {
            ((Message_0000000140CFA700*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C125F0()
    {
        pVtbl = g_00000001416B9DD0;
        if ((void*)this != (void*)((Default*)TradeTransactionCompleted_default_instance_))
        {
            if (pField18)
                pField18->DeletingDestructor(1);
            if (pField60)
                pField60->DeletingDestructor(1);
        }
    }
};

struct Element_140C125F0
{
    Msg_140C125F0 tMessage;                 // 0x00
    int nInUse;                             // 0x68
};

struct Array_40C92DC0
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C17490
};

struct Vector_140C125F0
{
    Element_140C125F0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[28];          // 0x18

    Element_140C125F0* begin() { return pData; }
    Element_140C125F0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_40C92DC0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C125F0& a, Element_140C125F0& b)
{
    Element_140C125F0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140CFA700*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C125F0* pFirst, Element_140C125F0* pMiddle, Element_140C125F0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C125F0* pNext = pMiddle;;)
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

struct Ring_140C125F0
{
    void* p00;                              // 0x00
    Vector_140C125F0 aSlots;                // 0x08
    unsigned long long nRead;               // 0x100
    unsigned long long nWrite;              // 0x108

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C125F0();
};

// 0x0000000140C125F0
void Ring_140C125F0::sub_0000000140C125F0()
{
    nWrite = Next(nWrite);
    if (nWrite == nRead || aSlots.pData[nWrite].nInUse != 0)
    {
        Rotate(aSlots.begin(), aSlots.begin() + nRead, aSlots.end());
        nRead = 0;
        nWrite = aSlots.nSize;
        unsigned long long nNew = aSlots.nSize ? aSlots.nSize * 2 : 1;
        if (nNew != 0)
            aSlots.resize(nNew);
        else
            aSlots.resize(2);
    }
}
