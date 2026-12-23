// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C911D0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Object_140D73900;
extern Object_140D73900* LobbyActivityChanged_default_instance_;   // 0x0000000141DEB8D0
extern const char g_00000001417A5818[];   // 0x00000001417A5818
struct Message_0000000140D74250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140D74250& from);   // 0x0000000140D74250
};

// The generated message.
struct Msg_140C911D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                 // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C911D0* pField18;                  // 0x18
    unsigned long long nField20;            // 0x20
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        nField20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C911D0& from)
    {
        ((Message_0000000140D74250*)this)->MergeFrom((const Message_0000000140D74250&)from);
    }
    Msg_140C911D0(const Msg_140C911D0& from) : pVtbl(g_00000001417A5818), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C911D0& operator=(const Msg_140C911D0& from)
    {
        if (&from != this)
        {
            ((Message_0000000140D74250*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C911D0()
    {
        pVtbl = g_00000001417A5818;
        if ((void*)this != (void*)LobbyActivityChanged_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Element_140C911D0
{
    Msg_140C911D0 tMessage;                 // 0x00
    int nInUse;                             // 0x28
};

struct Array_40C948E0
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C948E0
};

struct Vector_140C911D0
{
    Element_140C911D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[6];          // 0x18

    Element_140C911D0* begin() { return pData; }
    Element_140C911D0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_40C948E0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C911D0& a, Element_140C911D0& b)
{
    Element_140C911D0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140D74250*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C911D0* pFirst, Element_140C911D0* pMiddle, Element_140C911D0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C911D0* pNext = pMiddle;;)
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

struct Ring_140C911D0
{
    void* p00;                              // 0x00
    Vector_140C911D0 aSlots;                // 0x08
    unsigned long long nRead;               // 0x50
    unsigned long long nWrite;              // 0x58

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C911D0();
};

// 0x0000000140C911D0
void Ring_140C911D0::sub_0000000140C911D0()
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
