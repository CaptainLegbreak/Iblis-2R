struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1410F3980
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_1410F3980()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Callable_1410F3980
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
struct Function_1410F3980
{
    unsigned long long nWord;
    unsigned long long aCapture[5];

    ~Function_1410F3980()
    {
        Callable_1410F3980* pTarget = (*(unsigned char*)this & 1) ? (Callable_1410F3980*)(nWord & ~1ull) : (Callable_1410F3980*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Object_1410F3980
{
    void* p00;                              // 0x00
    String_1410F3980 tFirst;                // 0x08
    String_1410F3980 tSecond;               // 0x30
    unsigned char pad58[0x70 - 0x58];
    Function_1410F3980 tCallback;           // 0x70
};

// Destroys the object's callback and its two strings.
// 0x00000001410F3980
void sub_00000001410F3980(Object_1410F3980* pThis)
{
    pThis->~Object_1410F3980();
}
