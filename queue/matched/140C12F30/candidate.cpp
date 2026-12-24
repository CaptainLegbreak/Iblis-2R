// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C12F30
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Array_140C17D00;
struct Message_0000000140CE1E60;
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416B5CA8[];   // 0x00000001416B5CA8
class sub_0000000140CE1240_Object;
extern sub_0000000140CE1240_Object* ItemImbued_default_instance_;   // 0x0000000141CFC630
struct Message_0000000140CE1E60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_0000000140CE1E60& from);   // 0x0000000140CE1E60
};

// The generated message.
struct Msg_140C12F30
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C12F30* pField18;               // 0x18
    Deletable_140C12F30* pField20;               // 0x20
    Deletable_140C12F30* pField28;               // 0x28
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C12F30& from)
    {
        ((Message_0000000140CE1E60*)this)->MergeFrom((const Message_0000000140CE1E60&)from);
    }
    Msg_140C12F30(const Msg_140C12F30& from) : pVtbl(g_00000001416B5CA8), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C12F30& operator=(const Msg_140C12F30& from)
    {
        if (&from != this)
        {
            ((Message_0000000140CE1E60*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C12F30()
    {
        pVtbl = g_00000001416B5CA8;
        if ((void*)this != (void*)ItemImbued_default_instance_)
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

struct Element_140C12F30
{
    Msg_140C12F30 tMessage;                        // 0x00
    int nInUse;                             // 0x30
};

struct Array_140C17D00
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C17D00
};

struct Vector_140C12F30
{
    Element_140C12F30* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[28];          // 0x18

    Element_140C12F30* begin() { return pData; }
    Element_140C12F30* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_140C17D00*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C12F30& a, Element_140C12F30& b)
{
    Element_140C12F30 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_0000000140CE1E60*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C12F30* pFirst, Element_140C12F30* pMiddle, Element_140C12F30* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C12F30* pNext = pMiddle;;)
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

struct Ring_140C12F30
{
    void* p00;                              // 0x00
    Vector_140C12F30 aSlots;                       // 0x08
    unsigned long long nRead;               // 0x100
    unsigned long long nWrite;              // 0x108

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C12F30();
};

// 0x0000000140C12F30
void Ring_140C12F30::sub_0000000140C12F30()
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
