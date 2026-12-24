// iblis: std:c++17
// Destructor body of an object: destroys the member at 0x2B8, frees the owned buffer at 0x280, destroys the member
// at 0x260 and then the small-buffer callable at 0x10.
struct Callable_1404AA3C0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140077120(char* pThis);   // 0x0000000140077120
void sub_00000001404A9FF0(char* pThis);   // 0x00000001404A9FF0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1404AA3C0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    ~Function_1404AA3C0()
    {
        Callable_1404AA3C0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1404AA3C0*)(nWord & ~1ull) : (Callable_1404AA3C0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Member260_1404AA3C0
{
    char aData[0x20];
    ~Member260_1404AA3C0() { sub_00000001404A9FF0(aData); }
};

struct Buffer_1404AA3C0
{
    void* pData;                    // 0x00
    char pad08[0x10 - 0x08];
    long long nHandle;              // 0x10
    char pad18[0x38 - 0x18];

    ~Buffer_1404AA3C0()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member2B8_1404AA3C0
{
    char aData[0x10];
    ~Member2B8_1404AA3C0() { sub_0000000140077120(aData); }
};

struct Inner_1404AA3C0
{
    Function_1404AA3C0 tCallback;       // 0x000
    char pad030[0x250 - 0x030];
    Member260_1404AA3C0 tMember260;     // 0x250
    Buffer_1404AA3C0 tBuffer;           // 0x270
    Member2B8_1404AA3C0 tMember2B8;     // 0x2A8
};

struct Object_1404AA3C0
{
    char pad000[0x10];
    Inner_1404AA3C0 tInner;             // 0x010
};

// 0x00000001404AA3C0
void sub_00000001404AA3C0(Object_1404AA3C0* pObject)
{
    pObject->tInner.~Inner_1404AA3C0();
}
