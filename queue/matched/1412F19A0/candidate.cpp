#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412F19A0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412F19A0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_1412F19A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1412F19A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Held_14005FCE0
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1412F19A0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1412F19A0()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct ProtoString_14132B2C0;
struct Message_140BB7A90;
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
struct Message_1413A2550;
void sub_00000001413A2550(Message_1413A2550* pMessage);   // 0x00000001413A2550
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

struct Sink_1412F19A0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Send(void* pMessage);
};
struct MemberA_1412F19A0
{
    char data[0x20];

    __forceinline ~MemberA_1412F19A0() { sub_0000000140084B00((Map_140084B00*)this); }
};
struct MemberB_1412F19A0
{
    char data[0x68];

    __forceinline ~MemberB_1412F19A0() { sub_00000001413A2550((Message_1413A2550*)this); }
};
struct Object_1412F19A0
{
    Function_1412F19A0 t008;                // 0x08
    Function_1412F19A0 t030;                // 0x30
    MemberA_1412F19A0 t058;                 // 0x58
    Sink_1412F19A0* pSink;                  // 0x78
    String_1412F19A0 t080;                  // 0x80
    char unk0x0a8[8];
    MemberB_1412F19A0 t0B0;                 // 0xB0
    Vector_1412F19A0 t118;                  // 0x118

    Object_1412F19A0();
    virtual ~Object_1412F19A0() { 
        sub_0000000140BB7A90((Message_140BB7A90*)&t0B0, (const ProtoString_14132B2C0*)&t080);
        pSink->Send(&t0B0);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412F19A0::Object_1412F19A0() {}

// 0x00000001412F19A0 thunk vdtor:Object_1412F19A0
