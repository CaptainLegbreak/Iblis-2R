// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_141128310
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_141128310* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

extern "C" void* memset(void* p, int n, unsigned long long nBytes);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs the same function, seen through the types this unit names
extern void* g_00000001417E1380[];   // 0x00000001417E1380
struct Base_141128310
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08

    __forceinline Base_141128310() : pVtbl((const void* const*)g_00000001417E1380), p08(nullptr) {}
};
struct Message_0000000141227730 : Base_141128310
{
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    const char* p20;                        // 0x20
    const char* p28;                        // 0x28

    void MergeFrom(const Message_0000000141227730& tOther);   // 0x0000000141227730
    __forceinline Message_0000000141227730(const Message_0000000141227730& t, int)
    {
        ::google::protobuf::internal::GetEmptyString();
        n14 = 0;
        n18 = 0;
        n1C = 0;
        const char* const p = (const char*)g_0000000141DEAF58;
        p20 = p;
        p28 = p;
        memset(&n10, 0, 4);
        MergeFrom(t);
    }
    __forceinline Message_0000000141227730(const Message_0000000141227730& t)
    {
        ::google::protobuf::internal::GetEmptyString();
        const char* const p = (const char*)g_0000000141DEAF58;
        p20 = p;
        p28 = p;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        memset(&n10, 0, 4);
        MergeFrom(t);
    }
    __forceinline ~Message_0000000141227730() { (*reinterpret_cast<void* (*const*)(Message_0000000141227730*, unsigned int)>(pVtbl))(this, 0); }
};

struct Vector_141128310
{
    Message_0000000141227730* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Message_0000000141227730& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Message_0000000141227730* p, Message_0000000141227730* pEnd, Message_0000000141227730* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Message_0000000141227730(*p, 0);
    }
    static __forceinline void DestroyRange(Message_0000000141227730* p, Message_0000000141227730* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Message_0000000141227730();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nWanted ? nCapacity / 2 : nWanted - nCapacity);
            nCapacity = nNew;
            Message_0000000141227730* const pNew = static_cast<Message_0000000141227730*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Message_0000000141227730), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Message_0000000141227730& tValue);
};

// 0x0000000141128310
void Vector_141128310::PushBack(const Message_0000000141227730& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Message_0000000141227730* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Message_0000000141227730(pData[nIndex]);
    else
        new (pTo) Message_0000000141227730(tValue);
    ++nSize;
}
