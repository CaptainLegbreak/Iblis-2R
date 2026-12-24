struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A 0xB8-byte payload whose first member is an owned buffer (capacity negative when not owned).
struct Payload_14025E1B0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0xB8 - 0x18];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300

    ~Payload_14025E1B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Owner_140844990
{
    char a00[0x38];
    Payload_14025E1B0* pBegin;              // 0x38
    Payload_14025E1B0* pEnd;                // 0x40
};

// Removes the payload at the index by moving a copy of the last one into its place.
// 0x0000000140844990
void sub_0000000140844990(Owner_140844990* pThis, unsigned long long nIndex)
{
    Payload_14025E1B0 tLast(pThis->pEnd[-1]);
    ((String_14007A040*)(&pThis->pBegin[nIndex]))->MoveFrom(*(String_14007A040*)(&tLast));
    (pThis->pEnd - 1)->~Payload_14025E1B0();
    --pThis->pEnd;
}
