// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Deletable_140C13C70
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct sub_00000001406CC6E0_Object;
extern sub_00000001406CC6E0_Object* ItemSold_default_instance_;   // 0x0000000141CEDBF0
extern const char g_0000000141661858[];   // 0x0000000141661858
struct Message_00000001406CD160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001406CD160& from);   // 0x00000001406CD160
};

// The generated message.
struct Msg_140C13C70
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_140C13C70* pField18;                  // 0x18
    Deletable_140C13C70* pField20;                  // 0x20
    Deletable_140C13C70* pField28;                  // 0x28
    unsigned long long nField30;            // 0x30
    void SharedCtor()
    {
        nCachedSize = 0;
        pField18 = 0;
        pField20 = 0;
        pField28 = 0;
        nField30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C13C70& from)
    {
        ((Message_00000001406CD160*)this)->MergeFrom((const Message_00000001406CD160&)from);
    }
    Msg_140C13C70(const Msg_140C13C70& from) : pVtbl(g_0000000141661858), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C13C70& operator=(const Msg_140C13C70& from)
    {
        if (&from != this)
        {
            ((Message_00000001406CD160*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
    ~Msg_140C13C70()
    {
        pVtbl = g_0000000141661858;
        if ((void*)this != (void*)ItemSold_default_instance_)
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

struct Element_140C13C70
{
    Msg_140C13C70 tMessage;                 // 0x00
    int nInUse;                             // 0x38
};

struct Array_40183250
{
    void Resize(unsigned long long nNewSize);   // 0x000000014014E8F0
};

struct Vector_140C13C70
{
    Element_140C13C70* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[32];          // 0x18

    Element_140C13C70* begin() { return pData; }
    Element_140C13C70* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_40183250*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C13C70& a, Element_140C13C70& b)
{
    Element_140C13C70 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406CD160*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C13C70* pFirst, Element_140C13C70* pMiddle, Element_140C13C70* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C13C70* pNext = pMiddle;;)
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

struct Ring_140C13C70
{
    void* p00;                              // 0x00
    Vector_140C13C70 aSlots;                // 0x08
    unsigned long long nRead;               // 0x120
    unsigned long long nWrite;              // 0x128

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C13C70();
};

// 0x0000000140C13C70
void Ring_140C13C70::sub_0000000140C13C70()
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
