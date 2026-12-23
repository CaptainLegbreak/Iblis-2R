// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C8F7F0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_140183450;
struct Message_000000014073AC00;
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_000000014174DE68[];   // 0x000000014174DE68
struct sub_0000000140739E40_Object;
extern sub_0000000140739E40_Object* ItemBought_default_instance_;   // 0x0000000141DDCDF0
struct Message_000000014073AC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_000000014073AC00& from);   // 0x000000014073AC00
};

// The generated message.
struct Msg_140C8F7F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C8F7F0* pField18;               // 0x18
    Deletable_140C8F7F0* pField20;               // 0x20
    Deletable_140C8F7F0* pField28;               // 0x28
    unsigned long long n30;                 // 0x30
    bool b38;                               // 0x38
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        n30 = 0;
        b38 = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C8F7F0& from)
    {
        ((Message_000000014073AC00*)this)->MergeFrom((const Message_000000014073AC00&)from);
    }
    Msg_140C8F7F0(const Msg_140C8F7F0& from) : pVtbl(g_000000014174DE68), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C8F7F0& operator=(const Msg_140C8F7F0& from)
    {
        if (&from != this)
        {
            ((Message_000000014073AC00*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C8F7F0()
    {
        pVtbl = g_000000014174DE68;
        if ((void*)this != (void*)ItemBought_default_instance_)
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

struct Element_140C8F7F0
{
    Msg_140C8F7F0 tMessage;                        // 0x00
    int nInUse;                             // 0x40
};

struct Array_140183450
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140183450
};

struct Vector_140C8F7F0
{
    Element_140C8F7F0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[72];          // 0x18

    Element_140C8F7F0* begin() { return pData; }
    Element_140C8F7F0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140183450*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C8F7F0& a, Element_140C8F7F0& b)
{
    Element_140C8F7F0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_000000014073AC00*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C8F7F0* pFirst, Element_140C8F7F0* pMiddle, Element_140C8F7F0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C8F7F0* pNext = pMiddle;;)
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

struct Ring_140C8F7F0
{
    void* p00;                              // 0x00
    Vector_140C8F7F0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x260
    unsigned long long nWrite;              // 0x268

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C8F7F0();
};

// 0x0000000140C8F7F0
void Ring_140C8F7F0::sub_0000000140C8F7F0()
{
    nWrite = Next(nWrite);
    if (nWrite == nRead || aSlots.pData[nWrite].nInUse != 0)
    {
        Rotate(aSlots.begin(), aSlots.begin() + nRead, aSlots.end());
        nRead = 0;
        nWrite = aSlots.nSize;
        unsigned long long nNew = 1;
        if (aSlots.nSize)
            nNew = aSlots.nSize * 2;
        if (nNew != 0)
            aSlots.resize(nNew);
        else
            aSlots.resize(8);
    }
}
