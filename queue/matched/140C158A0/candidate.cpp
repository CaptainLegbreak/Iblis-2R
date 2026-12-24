// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C158A0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Object_140CEF630;
extern Object_140CEF630* LobbyActivityChanged_default_instance_;   // 0x0000000141CFC6A0
extern const char g_00000001416B82A0[];   // 0x00000001416B82A0
struct Message_0000000140CEFF80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_0000000140CEFF80& from);   // 0x0000000140CEFF80
};

// The generated message.
struct Msg_140C158A0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                 // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C158A0* pField18;                  // 0x18
    unsigned long long nField20;            // 0x20
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        nField20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C158A0& from)
    {
        ((Message_0000000140CEFF80*)this)->MergeFrom((const Message_0000000140CEFF80&)from);
    }
    Msg_140C158A0(const Msg_140C158A0& from) : pVtbl(g_00000001416B82A0), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C158A0& operator=(const Msg_140C158A0& from)
    {
        if (&from != this)
        {
            ((Message_0000000140CEFF80*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C158A0()
    {
        pVtbl = g_00000001416B82A0;
        if ((void*)this != (void*)LobbyActivityChanged_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
        }
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Element_140C158A0
{
    Msg_140C158A0 tMessage;                 // 0x00
    int nInUse;                             // 0x28
};

struct Array_40C948E0
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C18FB0
};

struct Vector_140C158A0
{
    Element_140C158A0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[6];          // 0x18

    Element_140C158A0* begin() { return pData; }
    Element_140C158A0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_40C948E0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C158A0& a, Element_140C158A0& b)
{
    Element_140C158A0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140CEFF80*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C158A0* pFirst, Element_140C158A0* pMiddle, Element_140C158A0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C158A0* pNext = pMiddle;;)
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

struct Ring_140C158A0
{
    void* p00;                              // 0x00
    Vector_140C158A0 aSlots;                // 0x08
    unsigned long long nRead;               // 0x50
    unsigned long long nWrite;              // 0x58

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C158A0();
};

// 0x0000000140C158A0
void Ring_140C158A0::sub_0000000140C158A0()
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
