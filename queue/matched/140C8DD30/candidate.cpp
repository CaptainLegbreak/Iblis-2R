// iblis: std:c++17
// Advances the write index of a ring buffer of protobuf messages; when the next slot is still in use the ring is
// rotated so its oldest entry comes first, and grown to twice the size.
#include <cstring>

struct Message_140732010;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140732010(Message_140732010* pMessage);   // 0x0000000140732010
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern const char g_000000014174CF38[];   // 0x000000014174CF38
struct Message_00000001407329D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const Message_00000001407329D0& from);   // 0x00000001407329D0
};

// The generated message.
struct Msg_140C8DD30
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pField18;                         // 0x18
    ProtoString_1413B9650* sField20;        // 0x20
    unsigned long long nField28;            // 0x28
    int nField30;                           // 0x30
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pField18 = 0;
        sField20 = g_0000000141DEAF58;
        nField30 = 0;
        nField28 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Msg_140C8DD30& from)
    {
        ((Message_00000001407329D0*)this)->MergeFrom((const Message_00000001407329D0&)from);
    }
    Msg_140C8DD30(const Msg_140C8DD30& from) : pVtbl(g_000000014174CF38), pMetadata(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    Msg_140C8DD30& operator=(const Msg_140C8DD30& from)
    {
        if (&from != this)
        {
            ((Message_00000001407329D0*)this)->Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Element_140C8DD30
{
    Msg_140C8DD30 tMessage;                 // 0x00
    int nInUse;                             // 0x38
    Element_140C8DD30(const Element_140C8DD30& from) : tMessage(from.tMessage), nInUse(from.nInUse) {}
    Element_140C8DD30& operator=(const Element_140C8DD30& from)
    {
        tMessage = from.tMessage;
        nInUse = from.nInUse;
        return *this;
    }
    ~Element_140C8DD30() { sub_0000000140732010((Message_140732010*)this); }
};

struct Array_40104940
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140104940
};

struct Vector_140C8DD30
{
    Element_140C8DD30* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aLocal[64];          // 0x18

    Element_140C8DD30* begin() { return pData; }
    Element_140C8DD30* end() { return pData + nSize; }
    void resize(unsigned long long nNewSize) { ((Array_40104940*)this)->Resize(nNewSize); }
};

inline void Swap(Element_140C8DD30& a, Element_140C8DD30& b)
{
    Element_140C8DD30 tTemp(a);
    // non-original: the state goes through a local, read again only after the call that sees the temporary
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Message_00000001407329D0*)&b.tMessage)->Clear();
        b.tMessage.MergeFrom(tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// std::rotate for forward iterators.
inline void Rotate(Element_140C8DD30* pFirst, Element_140C8DD30* pMiddle, Element_140C8DD30* pLast)
{
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C8DD30* pNext = pMiddle;;)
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

struct Ring_140C8DD30
{
    void* p00;                              // 0x00
    Vector_140C8DD30 aSlots;                // 0x08
    unsigned long long nRead;               // 0x220
    unsigned long long nWrite;              // 0x228

    unsigned long long Next(unsigned long long n)
    {
        return aSlots.nSize == 1 ? 0 : (n + 1) % aSlots.nSize;
    }
    void sub_0000000140C8DD30();
};

// 0x0000000140C8DD30
void Ring_140C8DD30::sub_0000000140C8DD30()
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
