// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Message_1406C2310;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001406C2310(Message_1406C2310* pMessage);   // 0x00000001406C2310
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern const char g_0000000141660370[];   // 0x0000000141660370
struct Message_00000001406C2CD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001406C2CD0& from);   // 0x00000001406C2CD0
};

// The generated message.
struct Msg_140C12400
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    ProtoString_14132B2C0* sField20;        // 0x20
    unsigned long long nField28;            // 0x28
    int nField30;                           // 0x30
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pField18 = 0;
        sField20 = g_0000000141CFBD30;
        nField30 = 0;
        nField28 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C12400& from)
    {
        ((Message_00000001406C2CD0*)this)->MergeFrom((const Message_00000001406C2CD0&)from);
    }
    Msg_140C12400(const Msg_140C12400& from) : pVtbl(g_0000000141660370), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C12400& operator=(const Msg_140C12400& from)
    {
        if (&from != this)
        {
            ((Message_00000001406C2CD0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C12400
{
    Msg_140C12400 tMessage;                 // 0x00
    int nInUse;                             // 0x38
    Element_140C12400(const Element_140C12400& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C12400& operator=(const Element_140C12400& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C12400() { sub_00000001406C2310((Message_1406C2310*)this); }
};

struct Array_40104940
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400E8290
};

struct Vector_140C12400
{
    Element_140C12400* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[64];          // 0x18

    Element_140C12400* begin() { return pData; }
    Element_140C12400* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_40104940*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C12400& a, Element_140C12400& b)
{
    Element_140C12400 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001406C2CD0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C12400* pFirst, Element_140C12400* pMiddle, Element_140C12400* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C12400* pNext = pMiddle;;)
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

struct Ring_140C12400
{
    void* p00;                              // 0x00
    Vector_140C12400 aSlots;                // 0x08
    unsigned long long nRead;               // 0x220
    unsigned long long nWrite;              // 0x228

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C12400();
};

// 0x0000000140C12400
void Ring_140C12400::sub_0000000140C12400()
{
    nWrite = Next(nWrite);
    if (nWrite == nRead || aSlots.pData[nWrite].nInUse != 0)
    {
        Rotate(aSlots.begin(), aSlots.begin() + nRead, aSlots.end());
        nRead = 0;
        nWrite = aSlots.nSize;
        unsigned long long nNew = aSlots.nSize == 0 ? 1 : aSlots.nSize * 2;
        if (nNew != 0)
            aSlots.resize(nNew);
        else
            aSlots.resize(8);
    }
}
