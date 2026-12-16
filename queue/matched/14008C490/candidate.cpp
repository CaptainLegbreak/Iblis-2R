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
struct Function_000000014008C490
{
    union { unsigned long long nWord; unsigned char nTag; };
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    ~Function_000000014008C490()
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

struct Buffer_000000014008C490
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer_000000014008C490()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Record_000000014008C490
{
    Buffer_000000014008C490 tFirst;           // 0x00
    char unk0x18[0x30 - 0x18];
    Buffer_000000014008C490 tSecond;          // 0x30
    char unk0x48[0x70 - 0x48];
    Function_000000014008C490 tCallback;      // 0x70
};

// Destructor: the callback, then the second and first buffers.
// 0x000000014008C490
void sub_000000014008C490(Record_000000014008C490* pRecord)
{
    pRecord->~Record_000000014008C490();
}
