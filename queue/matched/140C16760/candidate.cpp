// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C16760
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Deletable_00000001406C81D0;
extern Deletable_00000001406C81D0* KeybindingsUpdated_default_instance_;   // 0x0000000141CEDBD8
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
struct Array_1406B4820;
__declspec(noalias) void sub_00000001406B4820(Array_1406B4820* pField);   // 0x00000001406B4820
extern const char g_0000000141660FC8[];   // 0x0000000141660FC8
struct Repeated_140C16760
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Repeated_140C16760() : ppElements(0), nSize(0), nAllocated(0), nTotal(0) {}
    ~Repeated_140C16760() { sub_00000001406B4820((Array_1406B4820*)this); }
};

struct Metadata_140C16760
{
    void* p;                                // 0x00

    Metadata_140C16760(int) : p(0) {}
    ~Metadata_140C16760() { sub_0000000140A02FE0(this); }
};

struct Message_00000001406C9B20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001406C9B20& from);   // 0x00000001406C9B20
};

// The generated message.
struct Msg_140C16760
{
    const void* pVtbl;                      // 0x00
    Metadata_140C16760 pMetadata;                 // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C16760* pField18;                  // 0x18
    Repeated_140C16760 aField20;            // 0x20
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C16760& from)
    {
        ((Message_00000001406C9B20*)this)->MergeFrom((const Message_00000001406C9B20&)from);
    }
    Msg_140C16760(const Msg_140C16760& from) : pVtbl(g_0000000141660FC8), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C16760& operator=(const Msg_140C16760& from)
    {
        if (&from != this)
        {
            ((Message_00000001406C9B20*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C16760()
    {
        pVtbl = g_0000000141660FC8;
        if ((void*)this != (void*)KeybindingsUpdated_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
        }
    }
};

struct Element_140C16760
{
    Msg_140C16760 tMessage;                 // 0x00
    int nInUse;                             // 0x38
};

struct Array_4015C260
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140131240
};

struct Vector_140C16760
{
    Element_140C16760* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[8];          // 0x18

    Element_140C16760* begin() { return pData; }
    Element_140C16760* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_4015C260*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C16760& a, Element_140C16760& b)
{
    Element_140C16760 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406C9B20*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C16760* pFirst, Element_140C16760* pMiddle, Element_140C16760* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C16760* pNext = pMiddle;;)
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

struct Ring_140C16760
{
    void* p00;                              // 0x00
    Vector_140C16760 aSlots;                // 0x08
    unsigned long long nRead;               // 0x60
    unsigned long long nWrite;              // 0x68

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C16760();
};

// 0x0000000140C16760
void Ring_140C16760::sub_0000000140C16760()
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
