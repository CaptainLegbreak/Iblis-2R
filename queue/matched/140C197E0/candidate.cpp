// iblis: std:c++17
#include <new>
// std::rotate for the slots of a ring buffer of protobuf messages.
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern void* g_00000001416B8E50[];   // 0x00000001416B8E50
struct Message_0000000140CF3A60
{
    void MergeFrom(const Message_0000000140CF3A60& from);   // 0x0000000140CF3A60
};
struct Message_140CF1DA0
{
    void SharedDtor();   // 0x0000000140CF1DA0
};
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Clearable_140C197E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};
struct Metadata_140C197E0
{
    void* p;                                // 0x00

    Metadata_140C197E0() : p(nullptr) {}
    ~Metadata_140C197E0() { sub_0000000140A02FE0(this); }
};
struct Repeated_140C197E0
{
    void* p00;                              // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nCachedSize;                        // 0x10

    Repeated_140C197E0() : p00(nullptr), nSize(0), nCount(0), nCachedSize(0) {}
    ~Repeated_140C197E0() { sub_00000001406B4820((Array_1406B4820*)this); }
};
struct Msg_140C197E0
{
    const void* pVtbl;                      // 0x00
    Metadata_140C197E0 tMetadata;           // 0x08
    unsigned long long nHasBits;            // 0x10
    ProtoString_14132B2C0* pString18;       // 0x18
    ProtoString_14132B2C0* pString20;       // 0x20
    void* apFirst[4];                       // 0x28
    Repeated_140C197E0 tRepeated;           // 0x48
    void* apSecond[9];                      // 0x60

    Msg_140C197E0(const Msg_140C197E0& from) : pVtbl(g_00000001416B8E50)
    {
        ::google::protobuf::internal::GetEmptyString();
        nHasBits = 0;
        pString18 = g_0000000141CFBD30;
        pString20 = g_0000000141CFBD30;
        apFirst[0] = nullptr;
        apFirst[1] = nullptr;
        apFirst[2] = nullptr;
        apFirst[3] = nullptr;
        for (int i = 0; i < 9; ++i)
            apSecond[i] = nullptr;
        ((Message_0000000140CF3A60*)this)->MergeFrom((const Message_0000000140CF3A60&)from);
    }
    Msg_140C197E0& operator=(const Msg_140C197E0& from)
    {
        if (&from != this)
        {
            ((Clearable_140C197E0*)this)->Clear();
            ((Message_0000000140CF3A60*)this)->MergeFrom((const Message_0000000140CF3A60&)from);
        }
        return *this;
    }
    ~Msg_140C197E0()
    {
        pVtbl = g_00000001416B8E50;
        ((Message_140CF1DA0*)this)->SharedDtor();
    }
};
// A slot of the buffer: room for one message, and whether it is in use.
struct Element_140C197E0
{
    alignas(16) char aData[sizeof(Msg_140C197E0)];   // 0x00
    int nInUse;                             // 0xA8

    Msg_140C197E0& Get() { return *(Msg_140C197E0*)aData; }
    const Msg_140C197E0& Get() const { return *(const Msg_140C197E0*)aData; }
};

inline void Swap(Element_140C197E0& a, Element_140C197E0& b)
{
    Element_140C197E0 tTemp;
    new (tTemp.aData) Msg_140C197E0(a.Get());
    tTemp.nInUse = a.nInUse;
    int nState = tTemp.nInUse;
    a.Get() = b.Get();
    a.nInUse = b.nInUse;
    if (&tTemp.Get() != &b.Get())
    {
        b.Get() = tTemp.Get();
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
    tTemp.Get().~Msg_140C197E0();
}

// 0x0000000140C197E0
Element_140C197E0* sub_0000000140C197E0(Element_140C197E0* pFirst, Element_140C197E0* pMiddle, Element_140C197E0* pLast)
{
    Element_140C197E0* const pResult = pFirst + (pLast - pMiddle);
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C197E0* pNext = pMiddle;;)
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
    return pResult;
}
