// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C8E3E0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_140C93230;
struct Message_0000000140D6BFA0;
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417A4240[];   // 0x00000001417A4240
class sub_0000000140D6B590_Object;
extern sub_0000000140D6B590_Object* ItemPickedUp_default_instance_;   // 0x0000000141DEB890
struct Message_0000000140D6BFA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_0000000140D6BFA0& from);   // 0x0000000140D6BFA0
};

// The generated message.
struct Msg_140C8E3E0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C8E3E0* pField18;               // 0x18
    Deletable_140C8E3E0* pField20;               // 0x20
    Deletable_140C8E3E0* pField28;               // 0x28
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C8E3E0& from)
    {
        ((Message_0000000140D6BFA0*)this)->MergeFrom((const Message_0000000140D6BFA0&)from);
    }
    Msg_140C8E3E0(const Msg_140C8E3E0& from) : pVtbl(g_00000001417A4240), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C8E3E0& operator=(const Msg_140C8E3E0& from)
    {
        if (&from != this)
        {
            ((Message_0000000140D6BFA0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C8E3E0()
    {
        pVtbl = g_00000001417A4240;
        if ((void*)this != (void*)ItemPickedUp_default_instance_)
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

struct Element_140C8E3E0
{
    Msg_140C8E3E0 tMessage;                        // 0x00
    int nInUse;                             // 0x30
};

struct Array_140C93230
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C93230
};

struct Vector_140C8E3E0
{
    Element_140C8E3E0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[28];          // 0x18

    Element_140C8E3E0* begin() { return pData; }
    Element_140C8E3E0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140C93230*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C8E3E0& a, Element_140C8E3E0& b)
{
    Element_140C8E3E0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140D6BFA0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C8E3E0* pFirst, Element_140C8E3E0* pMiddle, Element_140C8E3E0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C8E3E0* pNext = pMiddle;;)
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

struct Ring_140C8E3E0
{
    void* p00;                              // 0x00
    Vector_140C8E3E0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x100
    unsigned long long nWrite;              // 0x108

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C8E3E0();
};

// 0x0000000140C8E3E0
void Ring_140C8E3E0::sub_0000000140C8E3E0()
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
            aSlots.resize(4);
    }
}
