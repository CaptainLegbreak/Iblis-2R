#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1413801F0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1413801F0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_1413801F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1413801F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Held_140064BE0
{
    virtual void Destroy(int nFlags);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1413801F0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1413801F0()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct ProtoString_1413B9650;
struct Message_140C32A00;
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
struct Message_141431380;
void sub_0000000141431380(Message_141431380* pMessage);   // 0x0000000141431380
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

struct Sink_1413801F0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Send(void* pMessage);
};
struct MemberA_1413801F0
{
    char data[0x20];

    __forceinline ~MemberA_1413801F0() { sub_0000000140095510((Map_140095510*)this); }
};
struct MemberB_1413801F0
{
    char data[0x68];

    __forceinline ~MemberB_1413801F0() { sub_0000000141431380((Message_141431380*)this); }
};
struct Object_1413801F0
{
    Function_1413801F0 t008;                // 0x08
    Function_1413801F0 t030;                // 0x30
    MemberA_1413801F0 t058;                 // 0x58
    Sink_1413801F0* pSink;                  // 0x78
    String_1413801F0 t080;                  // 0x80
    char unk0x0a8[8];
    MemberB_1413801F0 t0B0;                 // 0xB0
    Vector_1413801F0 t118;                  // 0x118

    Object_1413801F0();
    virtual ~Object_1413801F0() { 
        sub_0000000140C32A00((Message_140C32A00*)&t0B0, (const ProtoString_1413B9650*)&t080);
        pSink->Send(&t0B0);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413801F0::Object_1413801F0() {}

// 0x00000001413801F0 thunk vdtor:Object_1413801F0
