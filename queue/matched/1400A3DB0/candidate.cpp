union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Handler_1400A3DB0
{
    virtual void Destroy(int nFlags);
};

struct Function_1400A3DB0
{
    unsigned long long nTag;                // 0x00
    void* aCapture[4];                      // 0x08

    __forceinline ~Function_1400A3DB0()
    {
        Handler_1400A3DB0* pHandler = (*(const unsigned char*)&nTag & 1) ? (Handler_1400A3DB0*)(nTag & ~1ULL) : (Handler_1400A3DB0*)this;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An array whose capacity is negative when it does not own its memory.
struct Array_1400A3DB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Array_1400A3DB0()
    {
        if (nCapacity >= 0)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A flag that says whether something is there; it is cleared at the end.
struct Flag_1400A3DB0
{
    bool bSet;

    __forceinline ~Flag_1400A3DB0() { bSet = false; }
};

struct Object_1400A3DB0
{
    char unk0x000[0x38];
    Flag_1400A3DB0 tFirst;                  // 0x038
    char unk0x039[7];
    Flag_1400A3DB0 tSecond;                 // 0x040
    char unk0x041[7];
    Array_1400A3DB0 tItems;                 // 0x048
    char unk0x060[0x18];
    Function_1400A3DB0 tCallback0;          // 0x078
    Function_1400A3DB0 tCallback1;          // 0x0A0
    Function_1400A3DB0 tCallback2;          // 0x0C8
    Function_1400A3DB0 tCallback3;          // 0x0F0
    Function_1400A3DB0 tCallback4;          // 0x118
    Function_1400A3DB0 tCallback5;          // 0x140

    ~Object_1400A3DB0();
};

// Destroys the six callables, the array and the two flags.
// 0x00000001400A3DB0
Object_1400A3DB0::~Object_1400A3DB0()
{
}
