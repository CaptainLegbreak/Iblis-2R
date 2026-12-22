struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_14137A0C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18

    ~String_14137A0C0()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

String_14137A0C0* sub_0000000141379490(String_14137A0C0* pResult);   // 0x0000000141379490

struct Object_14137A0C0
{
    char aPad00[0x60];
    String_14137A0C0 tFirst;    // 0x60
    String_14137A0C0 tSecond;   // 0x88
};

// Resets both strings to the value the helper builds.
// 0x000000014137A0C0
void sub_000000014137A0C0(Object_14137A0C0* pThis)
{
    {
        String_14137A0C0 tValue;
        String_14137A0C0* pValue = sub_0000000141379490(&tValue);
        reinterpret_cast<String_140088E90*>(&pThis->tFirst)->MoveFrom(*reinterpret_cast<String_140088E90*>(pValue));
    }
    {
        String_14137A0C0 tValue;
        String_14137A0C0* pValue = sub_0000000141379490(&tValue);
        reinterpret_cast<String_140088E90*>(&pThis->tSecond)->MoveFrom(*reinterpret_cast<String_140088E90*>(pValue));
    }
}
