// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C8DB00
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Owned_140712390;
extern Owned_140712390* BGSLoginAttempt_default_instance_;   // 0x0000000141DDCD10
extern const char g_0000000141748A20[];   // 0x0000000141748A20
struct Message_0000000140712E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140712E90& from);   // 0x0000000140712E90
};

// The generated message.
struct Msg_140C8DB00
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28
    Deletable_140C8DB00* pField30;                  // 0x30
    void SharedCtor()
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        pField30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C8DB00& from)
    {
        ((Message_0000000140712E90*)this)->MergeFrom((const Message_0000000140712E90&)from);
    }
    Msg_140C8DB00(const Msg_140C8DB00& from) : pVtbl(g_0000000141748A20), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C8DB00& operator=(const Msg_140C8DB00& from)
    {
        if (&from != this)
        {
            ((Message_0000000140712E90*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C8DB00()
    {
        pVtbl = g_0000000141748A20;
        if ((void*)this != (void*)BGSLoginAttempt_default_instance_)
        {
            if (pField30)
                pField30->DeletingDestructor(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Element_140C8DB00
{
    Msg_140C8DB00 tMessage;                 // 0x00
    int nInUse;                             // 0x38
};

struct Array_4006A9D0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014006A9D0
};

struct Vector_140C8DB00
{
    Element_140C8DB00* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[80];          // 0x18

    Element_140C8DB00* begin() { return pData; }
    Element_140C8DB00* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_4006A9D0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C8DB00& a, Element_140C8DB00& b)
{
    Element_140C8DB00 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140712E90*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C8DB00* pFirst, Element_140C8DB00* pMiddle, Element_140C8DB00* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C8DB00* pNext = pMiddle;;)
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

struct Ring_140C8DB00
{
    void* p00;                              // 0x00
    Vector_140C8DB00 aSlots;                // 0x08
    unsigned long long nRead;               // 0x2A0
    unsigned long long nWrite;              // 0x2A8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C8DB00();
};

// 0x0000000140C8DB00
void Ring_140C8DB00::sub_0000000140C8DB00()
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
