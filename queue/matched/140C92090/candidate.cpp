// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C92090
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Deletable_0000000140737ED0;
extern Deletable_0000000140737ED0* KeybindingsUpdated_default_instance_;   // 0x0000000141DDCDE0
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
struct Array_140724520;
__declspec(noalias) void sub_0000000140724520(Array_140724520* pField);   // 0x0000000140724520
extern const char g_000000014174DB80[];   // 0x000000014174DB80
struct Repeated_140C92090
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C92090() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
    ~Repeated_140C92090() { sub_0000000140724520((Array_140724520*)this); }
};

struct Metadata_140C92090
{
    void* p;                                // 0x00

    Metadata_140C92090(int) : p(0) {}
    ~Metadata_140C92090() { sub_0000000140A7CCF0(this); }
};

struct Message_0000000140739820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140739820& from);   // 0x0000000140739820
};

// The generated message.
struct Msg_140C92090
{
    const void* pVtbl;                      // 0x00
    Metadata_140C92090 pMetadata;                 // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C92090* pField18;                  // 0x18
    Repeated_140C92090 aField20;            // 0x20
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C92090& from)
    {
        ((Message_0000000140739820*)this)->MergeFrom((const Message_0000000140739820&)from);
    }
    Msg_140C92090(const Msg_140C92090& from) : pVtbl(g_000000014174DB80), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C92090& operator=(const Msg_140C92090& from)
    {
        if (&from != this)
        {
            ((Message_0000000140739820*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C92090()
    {
        pVtbl = g_000000014174DB80;
        if ((void*)this != (void*)KeybindingsUpdated_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
        }
    }
};

struct Element_140C92090
{
    Msg_140C92090 tMessage;                 // 0x00
    int nInUse;                             // 0x38
};

struct Array_4015C260
{
    void Resize(unsigned long long nNewSize);   // 0x000000014015C260
};

struct Vector_140C92090
{
    Element_140C92090* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[8];          // 0x18

    Element_140C92090* begin() { return pData; }
    Element_140C92090* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_4015C260*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C92090& a, Element_140C92090& b)
{
    Element_140C92090 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140739820*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C92090* pFirst, Element_140C92090* pMiddle, Element_140C92090* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C92090* pNext = pMiddle;;)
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

struct Ring_140C92090
{
    void* p00;                              // 0x00
    Vector_140C92090 aSlots;                // 0x08
    unsigned long long nRead;               // 0x60
    unsigned long long nWrite;              // 0x68

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C92090();
};

// 0x0000000140C92090
void Ring_140C92090::sub_0000000140C92090()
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
