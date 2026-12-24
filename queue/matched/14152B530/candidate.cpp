struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_140759B70
{
    virtual void Destroy(int bFree);
};

// A callable kept inline, or on the heap when bit 0 of its first word is set.
struct Function_140759B70
{
    unsigned long long aWords[5];           // 0x00, the first is a tag

    ~Function_140759B70()
    {
        Callable_140759B70* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_140759B70*)(aWords[0] & ~1ull) : (Callable_140759B70*)this;
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct String_14075AEF0
{
    char bFlag;                             // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[0x20];                     // 0x20
};

struct Record_140759B70
{
    String_14075AEF0 tName;                 // 0x00
    char unk0x40[0xE0];                     // 0x40

    ~Record_140759B70();   // 0x000000014075AF20
};

struct Buffer_140759B70
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, top bit: pData is the local storage
    void* aLocal[16];                       // 0x18

    ~Buffer_140759B70()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct State_140759B70
{
    Buffer_140759B70 tValues;               // 0x000
    Record_140759B70 aRecords[4];           // 0x098
    Function_140759B70 tFirst;              // 0x518
    Function_140759B70 tSecond;             // 0x540
    bool b568;                              // 0x568
    bool b569;                              // 0x569
};
extern State_140759B70 g_0000000141F78950;   // 0x0000000141F78950

// Runs at exit: destroys the registry that 0x140759B70 makes on the first call.
// 0x000000014152B530
void sub_000000014152B530()
{
    g_0000000141F78950.~State_140759B70();
}
