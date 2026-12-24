// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C118F0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_140064B70;
struct Message_00000001406B1020;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_000000014165DB40[];   // 0x000000014165DB40
class Owned_1406B0350;
extern Owned_1406B0350* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141CEDB48
struct Message_00000001406B1020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001406B1020& from);   // 0x00000001406B1020
};

// The generated message.
struct Msg_140C118F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C118F0* pField18;               // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        n20 = 0;
        n28 = 0;
        n38 = 0;
        n30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C118F0& from)
    {
        ((Message_00000001406B1020*)this)->MergeFrom((const Message_00000001406B1020&)from);
    }
    Msg_140C118F0(const Msg_140C118F0& from) : pVtbl(g_000000014165DB40), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C118F0& operator=(const Msg_140C118F0& from)
    {
        if (&from != this)
        {
            ((Message_00000001406B1020*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C118F0()
    {
        pVtbl = g_000000014165DB40;
        if ((void*)this != (void*)BGSUtilQueryAttempt_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
        }
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Element_140C118F0
{
    Msg_140C118F0 tMessage;                        // 0x00
    int nInUse;                             // 0x40
};

struct Array_140064B70
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140064B70
};

struct Vector_140C118F0
{
    Element_140C118F0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[90];          // 0x18

    unsigned long long size() const { return nSize; }
    Element_140C118F0* begin() { return pData; }
    Element_140C118F0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140064B70*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C118F0& a, Element_140C118F0& b)
{
    Element_140C118F0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406B1020*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C118F0* pFirst, Element_140C118F0* pMiddle, Element_140C118F0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C118F0* pNext = pMiddle;;)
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

struct Ring_140C118F0
{
    void* p00;                              // 0x00
    Vector_140C118F0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x2F0
    unsigned long long nWrite;              // 0x2F8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C118F0();
};

// 0x0000000140C118F0
void Ring_140C118F0::sub_0000000140C118F0()
{
    Vector_140C118F0& tS = aSlots; nWrite = tS.nSize == 1 ? 0 : (nWrite + 1) % tS.nSize;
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
