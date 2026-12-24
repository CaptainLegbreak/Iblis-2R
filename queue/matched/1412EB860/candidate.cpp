struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1412EB860
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18

    ~String_1412EB860()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

String_1412EB860* sub_00000001412EAC30(String_1412EB860* pResult);   // 0x00000001412EAC30

struct Object_1412EB860
{
    char aPad00[0x60];
    String_1412EB860 tFirst;    // 0x60
    String_1412EB860 tSecond;   // 0x88
};

// Resets both strings to the value the helper builds.
// 0x00000001412EB860
void sub_00000001412EB860(Object_1412EB860* pThis)
{
    {
        String_1412EB860 tValue;
        String_1412EB860* pValue = sub_00000001412EAC30(&tValue);
        reinterpret_cast<String_14007A040*>(&pThis->tFirst)->MoveFrom(*reinterpret_cast<String_14007A040*>(pValue));
    }
    {
        String_1412EB860 tValue;
        String_1412EB860* pValue = sub_00000001412EAC30(&tValue);
        reinterpret_cast<String_14007A040*>(&pThis->tSecond)->MoveFrom(*reinterpret_cast<String_14007A040*>(pValue));
    }
}
