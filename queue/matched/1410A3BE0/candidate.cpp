// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1410A3BE0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1410A3BE0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

extern "C" void* memset(void* p, int n, unsigned long long nBytes);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs the same function, seen through the types this unit names
extern void* g_00000001416F3CA0[];   // 0x00000001416F3CA0
struct Base_1410A3BE0
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08

    __forceinline Base_1410A3BE0() : pVtbl((const void* const*)g_00000001416F3CA0), p08(nullptr) {}
};
struct Message_00000001411A2EC0 : Base_1410A3BE0
{
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    const char* p20;                        // 0x20
    const char* p28;                        // 0x28

    void MergeFrom(const Message_00000001411A2EC0& tOther);   // 0x00000001411A2EC0
    __forceinline Message_00000001411A2EC0(const Message_00000001411A2EC0& t, int)
    {
        ::google::protobuf::internal::GetEmptyString();
        n14 = 0;
        n18 = 0;
        n1C = 0;
        const char* const p = (const char*)g_0000000141CFBD30;
        p20 = p;
        p28 = p;
        memset(&n10, 0, 4);
        MergeFrom(t);
    }
    __forceinline Message_00000001411A2EC0(const Message_00000001411A2EC0& t)
    {
        ::google::protobuf::internal::GetEmptyString();
        const char* const p = (const char*)g_0000000141CFBD30;
        p20 = p;
        p28 = p;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        memset(&n10, 0, 4);
        MergeFrom(t);
    }
    __forceinline ~Message_00000001411A2EC0() { (*reinterpret_cast<void* (*const*)(Message_00000001411A2EC0*, unsigned int)>(pVtbl))(this, 0); }
};

struct Vector_1410A3BE0
{
    Message_00000001411A2EC0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Message_00000001411A2EC0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Message_00000001411A2EC0* p, Message_00000001411A2EC0* pEnd, Message_00000001411A2EC0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Message_00000001411A2EC0(*p, 0);
    }
    static __forceinline void DestroyRange(Message_00000001411A2EC0* p, Message_00000001411A2EC0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Message_00000001411A2EC0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nWanted ? nCapacity / 2 : nWanted - nCapacity);
            nCapacity = nNew;
            Message_00000001411A2EC0* const pNew = static_cast<Message_00000001411A2EC0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Message_00000001411A2EC0), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Message_00000001411A2EC0& tValue);
};

// 0x00000001410A3BE0
void Vector_1410A3BE0::PushBack(const Message_00000001411A2EC0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Message_00000001411A2EC0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Message_00000001411A2EC0(pData[nIndex]);
    else
        new (pTo) Message_00000001411A2EC0(tValue);
    ++nSize;
}
