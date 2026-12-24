struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14106F6A0
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_14106F6A0()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Callable_14106F6A0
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
struct Function_14106F6A0
{
    unsigned long long nWord;
    unsigned long long aCapture[5];

    ~Function_14106F6A0()
    {
        Callable_14106F6A0* pTarget = (*(unsigned char*)this & 1) ? (Callable_14106F6A0*)(nWord & ~1ull) : (Callable_14106F6A0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_14106F6A0
{
    void* p00;                              // 0x00
    String_14106F6A0 tFirst;                // 0x08
    String_14106F6A0 tSecond;               // 0x30
    unsigned char pad58[0x70 - 0x58];
    Function_14106F6A0 tCallback;           // 0x70
};

// Destroys the object's callback and its two strings.
// 0x000000014106F6A0
void sub_000000014106F6A0(Object_14106F6A0* pThis)
{
    pThis->~Object_14106F6A0();
}
