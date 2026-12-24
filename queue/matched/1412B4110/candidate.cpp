struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Callable_0000000140093760
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_00000001412B4110
{
    union { unsigned long long nWord; unsigned char nTag; };
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    ~Function_00000001412B4110()
    {
        Callable_0000000140093760* pTarget;
        if (nTag & 1)
            pTarget = (Callable_0000000140093760*)(nWord & ~1ull);
        else
            pTarget = (Callable_0000000140093760*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Buffer_00000001412B4110
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer_00000001412B4110()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_00000001412B4110
{
    Function_00000001412B4110 tCallback;      // 0x00
    Buffer_00000001412B4110 tFirst;           // 0x28
    char unk0x40[0x10];
    Buffer_00000001412B4110 tSecond;          // 0x50
    char unk0x68[0x10];
    Buffer_00000001412B4110 tThird;           // 0x78
};

struct Record_00000001412B4110
{
    char unk0x00[0x10];
    Entry_00000001412B4110 tEntry;            // 0x10
};

// Destructor: the entry's third, second and first buffers, then its callback.
// 0x00000001412B4110
void sub_00000001412B4110(Record_00000001412B4110* pRecord)
{
    pRecord->~Record_00000001412B4110();
}
