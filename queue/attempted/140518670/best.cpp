// iblis: std:c++17
// Destructor body of an object: destroys the member at 0x2B8, frees the owned buffer at 0x280, destroys the member
// at 0x260 and then the small-buffer callable at 0x10.
struct Callable_140518670
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
void sub_00000001405182A0(char* pThis);   // 0x00000001405182A0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140518670
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    ~Function_140518670()
    {
        Callable_140518670* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_140518670*)(nWord & ~1ull) : (Callable_140518670*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Member260_140518670
{
    char aData[0x20];
    ~Member260_140518670() { sub_00000001405182A0(aData); }
};

struct Buffer_140518670
{
    void* pData;                    // 0x00
    char pad08[0x10 - 0x08];
    long long nHandle;              // 0x10
    char pad18[0x38 - 0x18];

    ~Buffer_140518670()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member2B8_140518670
{
    char aData[0x10];
    ~Member2B8_140518670() { sub_0000000140085E30(aData); }
};

struct Inner_140518670
{
    Function_140518670 tCallback;       // 0x000
    char pad030[0x250 - 0x030];
    Member260_140518670 tMember260;     // 0x250
    Buffer_140518670 tBuffer;           // 0x270
    Member2B8_140518670 tMember2B8;     // 0x2A8
};

struct Object_140518670
{
    char pad000[0x10];
    Inner_140518670 tInner;             // 0x010
};

// 0x0000000140518670
void sub_0000000140518670(Object_140518670* pObject)
{
    pObject->tInner.~Inner_140518670();
}
