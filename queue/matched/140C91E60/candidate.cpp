// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C91E60
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_14006ABD0;
struct Message_000000014071EB40;
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_000000014174A140[];   // 0x000000014174A140
struct Deletable_000000014071D140;
extern Deletable_000000014071D140* SettingsUpdated_default_instance_;   // 0x0000000141DDCD40
struct Message_000000014071EB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_000000014071EB40& from);   // 0x000000014071EB40
};

// The generated message.
struct Msg_140C91E60
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C91E60* pField18;               // 0x18
    Deletable_140C91E60* pField20;               // 0x20
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C91E60& from)
    {
        ((Message_000000014071EB40*)this)->MergeFrom((const Message_000000014071EB40&)from);
    }
    Msg_140C91E60(const Msg_140C91E60& from) : pVtbl(g_000000014174A140), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C91E60& operator=(const Msg_140C91E60& from)
    {
        if (&from != this)
        {
            ((Message_000000014071EB40*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C91E60()
    {
        pVtbl = g_000000014174A140;
        if ((void*)this != (void*)SettingsUpdated_default_instance_)
        {
            if (pField18)
                pField18->DeletingDestructor(1);
            if (pField20)
                pField20->DeletingDestructor(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Element_140C91E60
{
    Msg_140C91E60 tMessage;                        // 0x00
    int nInUse;                             // 0x28
};

struct Array_14006ABD0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014006ABD0
};

struct Vector_140C91E60
{
    Element_140C91E60* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[48];          // 0x18

    Element_140C91E60* begin() { return pData; }
    Element_140C91E60* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_14006ABD0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C91E60& a, Element_140C91E60& b)
{
    Element_140C91E60 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_000000014071EB40*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C91E60* pFirst, Element_140C91E60* pMiddle, Element_140C91E60* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C91E60* pNext = pMiddle;;)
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

struct Ring_140C91E60
{
    void* p00;                              // 0x00
    Vector_140C91E60 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x1A0
    unsigned long long nWrite;              // 0x1A8

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C91E60();
};

// 0x0000000140C91E60
void Ring_140C91E60::sub_0000000140C91E60()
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
