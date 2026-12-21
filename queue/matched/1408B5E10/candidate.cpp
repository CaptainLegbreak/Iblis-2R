struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A 0xB8-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_1402A5F00
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0xB8 - 0x18];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050

    ~Payload_1402A5F00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Owner_1408B5E10
{
    char a00[0x38];
    Payload_1402A5F00* pBegin;              // 0x38
    Payload_1402A5F00* pEnd;                // 0x40
};

// Removes the payload at the index by moving a copy of the last one into its place.
// 0x00000001408B5E10
void sub_00000001408B5E10(Owner_1408B5E10* pThis, unsigned long long nIndex)
{
    Payload_1402A5F00 tLast(pThis->pEnd[-1]);
    ((String_140088E90*)(&pThis->pBegin[nIndex]))->MoveFrom(*(String_140088E90*)(&tLast));
    (pThis->pEnd - 1)->~Payload_1402A5F00();
    --pThis->pEnd;
}
