// iblis: std:c++17
#include <new>
// std::rotate for the slots of a ring buffer of protobuf messages.
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern void* g_00000001417A5CD0[];   // 0x00000001417A5CD0
struct Message_0000000140D77D30
{
    void MergeFrom(const Message_0000000140D77D30& from);   // 0x0000000140D77D30
};
struct Message_140D76070
{
    void SharedDtor();   // 0x0000000140D76070
};
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Clearable_140C95110
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};
struct Metadata_140C95110
{
    void* p;                                // 0x00

    Metadata_140C95110() : p(nullptr) {}
    ~Metadata_140C95110() { sub_0000000140A7CCF0(this); }
};
struct Repeated_140C95110
{
    void* p00;                              // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nCachedSize;                        // 0x10

    Repeated_140C95110() : p00(nullptr), nSize(0), nCount(0), nCachedSize(0) {}
    ~Repeated_140C95110() { sub_0000000140724520((Array_140724520*)this); }
};
struct Msg_140C95110
{
    const void* pVtbl;                      // 0x00
    Metadata_140C95110 tMetadata;           // 0x08
    unsigned long long nHasBits;            // 0x10
    ProtoString_1413B9650* pString18;       // 0x18
    ProtoString_1413B9650* pString20;       // 0x20
    void* apFirst[4];                       // 0x28
    Repeated_140C95110 tRepeated;           // 0x48
    void* apSecond[9];                      // 0x60

    Msg_140C95110(const Msg_140C95110& from) : pVtbl(g_00000001417A5CD0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nHasBits = 0;
        pString18 = g_0000000141DEAF58;
        pString20 = g_0000000141DEAF58;
        apFirst[0] = nullptr;
        apFirst[1] = nullptr;
        apFirst[2] = nullptr;
        apFirst[3] = nullptr;
        for (int i = 0; i < 9; ++i)
            apSecond[i] = nullptr;
        ((Message_0000000140D77D30*)this)->MergeFrom((const Message_0000000140D77D30&)from);
    }
    Msg_140C95110& operator=(const Msg_140C95110& from)
    {
        if (&from != this)
        {
            ((Clearable_140C95110*)this)->Clear();
            ((Message_0000000140D77D30*)this)->MergeFrom((const Message_0000000140D77D30&)from);
        }
        return *this;
    }
    ~Msg_140C95110()
    {
        pVtbl = g_00000001417A5CD0;
        ((Message_140D76070*)this)->SharedDtor();
    }
};
// A slot of the buffer: room for one message, and whether it is in use.
struct Element_140C95110
{
    alignas(16) char aData[sizeof(Msg_140C95110)];   // 0x00
    int nInUse;                             // 0xA8

    Msg_140C95110& Get() { return *(Msg_140C95110*)aData; }
    const Msg_140C95110& Get() const { return *(const Msg_140C95110*)aData; }
};

inline void Swap(Element_140C95110& a, Element_140C95110& b)
{
    Element_140C95110 tTemp;
    new (tTemp.aData) Msg_140C95110(a.Get());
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
    tTemp.Get().~Msg_140C95110();
}

// 0x0000000140C95110
Element_140C95110* sub_0000000140C95110(Element_140C95110* pFirst, Element_140C95110* pMiddle, Element_140C95110* pLast)
{
    Element_140C95110* const pResult = pFirst + (pLast - pMiddle);
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C95110* pNext = pMiddle;;)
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
