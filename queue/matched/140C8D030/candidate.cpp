// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Message_140747900;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140747900(Message_140747900* pMessage);   // 0x0000000140747900
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern const char g_000000014174F9E8[];   // 0x000000014174F9E8
struct Message_00000001407483C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001407483C0& from);   // 0x00000001407483C0
};

// The generated message.
struct Msg_140C8D030
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                 // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* sField18;        // 0x18
    ProtoString_1413B9650* sField20;        // 0x20
    unsigned long long nField28;            // 0x28
    int nField30;                           // 0x30
    int nField34;                           // 0x34
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        sField18 = g_0000000141DEAF58;
        sField20 = g_0000000141DEAF58;
        nField28 = 0;
        nField30 = 0;
        nField34 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C8D030& from)
    {
        ((Message_00000001407483C0*)this)->MergeFrom((const Message_00000001407483C0&)from);
    }
    Msg_140C8D030(const Msg_140C8D030& from) : pVtbl(g_000000014174F9E8), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C8D030& operator=(const Msg_140C8D030& from)
    {
        if (&from != this)
        {
            ((Message_00000001407483C0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C8D030
{
    Msg_140C8D030 tMessage;                 // 0x00
    int nInUse;                             // 0x38
    Element_140C8D030(const Element_140C8D030& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C8D030& operator=(const Element_140C8D030& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C8D030() { sub_0000000140747900((Message_140747900*)this); }
};

struct Array_406B89A0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001406B89A0
};

struct Vector_140C8D030
{
    Element_140C8D030* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[8];          // 0x18

    Element_140C8D030* begin() { return pData; }
    Element_140C8D030* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_406B89A0*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C8D030& a, Element_140C8D030& b)
{
    Element_140C8D030 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001407483C0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C8D030* pFirst, Element_140C8D030* pMiddle, Element_140C8D030* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C8D030* pNext = pMiddle;;)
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

struct Ring_140C8D030
{
    void* p00;                              // 0x00
    Vector_140C8D030 aSlots;                // 0x08
    unsigned long long nRead;               // 0x60
    unsigned long long nWrite;              // 0x68

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C8D030();
};

// 0x0000000140C8D030
void Ring_140C8D030::sub_0000000140C8D030()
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
