struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_1407CA910
{
    virtual void Destroy(int bFree);
};

// A callable kept inline, or on the heap when bit 0 of its first word is set.
struct Function_1407CA910
{
    unsigned long long aWords[5];           // 0x00, the first is a tag

    ~Function_1407CA910()
    {
        Callable_1407CA910* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1407CA910*)(aWords[0] & ~1ull) : (Callable_1407CA910*)this;
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct String_1407CBBE0
{
    char bFlag;                             // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[0x20];                     // 0x20
};

struct Record_1407CA910
{
    String_1407CBBE0 tName;                 // 0x00
    char unk0x40[0xE0];                     // 0x40

    ~Record_1407CA910();   // 0x00000001407CBC10
};

struct Buffer_1407CA910
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, top bit: pData is the local storage
    void* aLocal[16];                       // 0x18

    ~Buffer_1407CA910()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct State_1407CA910
{
    Buffer_1407CA910 tValues;               // 0x000
    Record_1407CA910 aRecords[4];           // 0x098
    Function_1407CA910 tFirst;              // 0x518
    Function_1407CA910 tSecond;             // 0x540
    bool b568;                              // 0x568
    bool b569;                              // 0x569
};
extern State_1407CA910 g_0000000142067F40;   // 0x0000000142067F40

// Runs at exit: destroys the registry that 0x1407CA910 makes on the first call.
// 0x00000001415B9CD0
void sub_00000001415B9CD0()
{
    g_0000000142067F40.~State_1407CA910();
}
