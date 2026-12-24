// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C13EC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_14014EAF0;
struct Message_00000001406CAF00;
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416612B8[];   // 0x00000001416612B8
struct sub_00000001406CA140_Object;
extern sub_00000001406CA140_Object* ItemBought_default_instance_;   // 0x0000000141CEDBE0
struct Message_00000001406CAF00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001406CAF00& from);   // 0x00000001406CAF00
};

// The generated message.
struct Msg_140C13EC0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C13EC0* pField18;               // 0x18
    Deletable_140C13EC0* pField20;               // 0x20
    Deletable_140C13EC0* pField28;               // 0x28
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
    void MergeFrom(const Msg_140C13EC0& from)
    {
        ((Message_00000001406CAF00*)this)->MergeFrom((const Message_00000001406CAF00&)from);
    }
    Msg_140C13EC0(const Msg_140C13EC0& from) : pVtbl(g_00000001416612B8), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C13EC0& operator=(const Msg_140C13EC0& from)
    {
        if (&from != this)
        {
            ((Message_00000001406CAF00*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C13EC0()
    {
        pVtbl = g_00000001416612B8;
        if ((void*)this != (void*)ItemBought_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
            if (pField20)
                pField20->DeletingDestructor(1);
            if (pField28)
                pField28->DeletingDestructor(1);
        }
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Element_140C13EC0
{
    Msg_140C13EC0 tMessage;                        // 0x00
    int nInUse;                             // 0x40
};

struct Array_14014EAF0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014014EAF0
};

struct Vector_140C13EC0
{
    Element_140C13EC0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[72];          // 0x18

    Element_140C13EC0* begin() { return pData; }
    Element_140C13EC0* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_14014EAF0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C13EC0& a, Element_140C13EC0& b)
{
    Element_140C13EC0 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406CAF00*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C13EC0* pFirst, Element_140C13EC0* pMiddle, Element_140C13EC0* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C13EC0* pNext = pMiddle;;)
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

struct Ring_140C13EC0
{
    void* p00;                              // 0x00
    Vector_140C13EC0 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x260
    unsigned long long nWrite;              // 0x268

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C13EC0();
};

// 0x0000000140C13EC0
void Ring_140C13EC0::sub_0000000140C13EC0()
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
