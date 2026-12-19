struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Callable_00000001400A4060
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_000000014133ABC0
{
    union { unsigned long long nWord; unsigned char nTag; };
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    ~Function_000000014133ABC0()
    {
        Callable_00000001400A4060* pTarget;
        if (nTag & 1)
            pTarget = (Callable_00000001400A4060*)(nWord & ~1ull);
        else
            pTarget = (Callable_00000001400A4060*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Buffer_000000014133ABC0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer_000000014133ABC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_000000014133ABC0
{
    Function_000000014133ABC0 tCallback;      // 0x00
    Buffer_000000014133ABC0 tFirst;           // 0x28
    char unk0x40[0x10];
    Buffer_000000014133ABC0 tSecond;          // 0x50
    char unk0x68[0x10];
    Buffer_000000014133ABC0 tThird;           // 0x78
};

struct Record_000000014133ABC0
{
    char unk0x00[0x10];
    Entry_000000014133ABC0 tEntry;            // 0x10
};

// Destructor: the entry's third, second and first buffers, then its callback.
// 0x000000014133ABC0
void sub_000000014133ABC0(Record_000000014133ABC0* pRecord)
{
    pRecord->~Record_000000014133ABC0();
}
