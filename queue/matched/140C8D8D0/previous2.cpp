// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C8D8D0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_14006A7D0;
struct Message_0000000140721A80;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_000000014174A968[];   // 0x000000014174A968
class Owned_140721270;
extern Owned_140721270* BGSDisconnect_default_instance_;   // 0x0000000141DDCD60
// iblis: differs the same global, seen through the types this unit names
struct Message_0000000140721A80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140721A80& from);   // 0x0000000140721A80
};

// The generated message.
struct Msg_140C8D8D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C8D8D0* pField18;               // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        n20 = 0;
        n28 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C8D8D0& from)
    {
        ((Message_0000000140721A80*)this)->MergeFrom((const Message_0000000140721A80&)from);
    }
    Msg_140C8D8D0(const Msg_140C8D8D0& from) : pVtbl(g_000000014174A968), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C8D8D0& operator=(const Msg_140C8D8D0& from)
    {
        if (&from != this)
        {
            ((Message_0000000140721A80*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C8D8D0()
    {
        pVtbl = g_000000014174A968;
        if ((void*)this != (void*)BGSDisconnect_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Element_140C8D8D0
{
    Msg_140C8D8D0 tMessage;                        // 0x00
    int nInUse;                             // 0x30
};

struct Array_14006A7D0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014006A7D0
};

struct Vector_140C8D8D0
{
    Element_140C8D8D0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[70];          // 0x18

    Element_140C8D8D0* begin() { return pData; }
    Element_140C8D8D0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_14006A7D0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C8D8D0& a, Element_140C8D8D0& b)
{
    Element_140C8D8D0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140721A80*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C8D8D0* pFirst, Element_140C8D8D0* pMiddle, Element_140C8D8D0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C8D8D0* pNext = pMiddle;;)
        {
            Swap(*pFirst, *pNext);
            if (++pFirst == pMiddle)
            {
                if (++pNext == pLast)
                    break;
                pMiddle = pNext;
            }
            else if (++pNext == pLast)
                pNext = pMiddle;
        }
    }
}

struct Ring_140C8D8D0
{
    void* p00;                              // 0x00
    Vector_140C8D8D0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x250
    unsigned long long nWrite;              // 0x258

    unsigned long long Next(unsigned long long n)
    {
        if (aSlots.nSize == 1)
            return 0;
        return (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C8D8D0();
};

// 0x0000000140C8D8D0
void Ring_140C8D8D0::sub_0000000140C8D8D0()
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
            aSlots.resize(10);
    }
}
