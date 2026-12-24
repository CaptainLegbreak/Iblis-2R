// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C121D0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Owned_1406A2690;
extern Owned_1406A2690* BGSLoginAttempt_default_instance_;   // 0x0000000141CEDB00
extern const char g_000000014165BE20[];   // 0x000000014165BE20
struct Message_00000001406A3190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001406A3190& from);   // 0x00000001406A3190
};

// The generated message.
struct Msg_140C121D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28
    Deletable_140C121D0* pField30;                  // 0x30
    void SharedCtor()
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        pField30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C121D0& from)
    {
        ((Message_00000001406A3190*)this)->MergeFrom((const Message_00000001406A3190&)from);
    }
    Msg_140C121D0(const Msg_140C121D0& from) : pVtbl(g_000000014165BE20), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C121D0& operator=(const Msg_140C121D0& from)
    {
        if (&from != this)
        {
            ((Message_00000001406A3190*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C121D0()
    {
        pVtbl = g_000000014165BE20;
        if ((void*)this != (void*)BGSLoginAttempt_default_instance_)
        {
            if (pField30)
                pField30->DeletingDestructor(1);
        }
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Element_140C121D0
{
    Msg_140C121D0 tMessage;                 // 0x00
    int nInUse;                             // 0x38
};

struct Array_4006A9D0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400653A0
};

struct Vector_140C121D0
{
    Element_140C121D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[80];          // 0x18

    Element_140C121D0* begin() { return pData; }
    Element_140C121D0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_4006A9D0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C121D0& a, Element_140C121D0& b)
{
    Element_140C121D0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406A3190*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C121D0* pFirst, Element_140C121D0* pMiddle, Element_140C121D0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C121D0* pNext = pMiddle;;)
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

struct Ring_140C121D0
{
    void* p00;                              // 0x00
    Vector_140C121D0 aSlots;                // 0x08
    unsigned long long nRead;               // 0x2A0
    unsigned long long nWrite;              // 0x2A8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C121D0();
};

// 0x0000000140C121D0
void Ring_140C121D0::sub_0000000140C121D0()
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
