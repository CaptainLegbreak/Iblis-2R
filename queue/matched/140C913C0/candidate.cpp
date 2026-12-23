// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C913C0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Default;
extern void* CharacterDeleted_default_instance_;   // 0x0000000141DDCE20
extern const char g_000000014174ED50[];   // 0x000000014174ED50
struct Message_00000001407423D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001407423D0& from);   // 0x00000001407423D0
};

// The generated message.
struct Msg_140C913C0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C913C0* pField18;                  // 0x18
    Deletable_140C913C0* pField20;                  // 0x20
    Deletable_140C913C0* pField28;                  // 0x28
    int nField30;                           // 0x30
    int nField34;                           // 0x34
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        nField30 = 0;
        nField34 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C913C0& from)
    {
        ((Message_00000001407423D0*)this)->MergeFrom((const Message_00000001407423D0&)from);
    }
    Msg_140C913C0(const Msg_140C913C0& from) : pVtbl(g_000000014174ED50), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C913C0& operator=(const Msg_140C913C0& from)
    {
        if (&from != this)
        {
            ((Message_00000001407423D0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C913C0()
    {
        pVtbl = g_000000014174ED50;
        if ((void*)this != (void*)((Default*)CharacterDeleted_default_instance_))
        {
            if (pField18)
                pField18->DeletingDestructor(1);
            if (pField20)
                pField20->DeletingDestructor(1);
            if (pField28)
                pField28->DeletingDestructor(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Element_140C913C0
{
    Msg_140C913C0 tMessage;                 // 0x00
    int nInUse;                             // 0x38
};

struct Array_404E9300
{
    void Resize(unsigned long long nNewSize);   // 0x00000001404E9300
};

struct Vector_140C913C0
{
    Element_140C913C0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[16];          // 0x18

    Element_140C913C0* begin() { return pData; }
    Element_140C913C0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_404E9300*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C913C0& a, Element_140C913C0& b)
{
    Element_140C913C0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001407423D0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C913C0* pFirst, Element_140C913C0* pMiddle, Element_140C913C0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C913C0* pNext = pMiddle;;)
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

struct Ring_140C913C0
{
    void* p00;                              // 0x00
    Vector_140C913C0 aSlots;                // 0x08
    unsigned long long nRead;               // 0xA0
    unsigned long long nWrite;              // 0xA8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C913C0();
};

// 0x0000000140C913C0
void Ring_140C913C0::sub_0000000140C913C0()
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
