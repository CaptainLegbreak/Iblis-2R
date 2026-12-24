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

struct Array_140208280;
void Assign(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

// An owned array: freed (when owned) and then given the other's storage.
struct Array_14088E200
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (negative: not owned)

    Array_14088E200& operator=(Array_14088E200&& tOther)
    {
        if (this != &tOther)
        {
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            Assign((Array_140208280*)this, (Array_140208280*)&tOther);
        }
        return *this;
    }
};

struct Record_14088E200
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    long long n10;                          // 0x10
    long long n18;                          // 0x18
    long long n20;                          // 0x20
    long long n28;                          // 0x28
    long long n30;                          // 0x30
    Array_14088E200 tArray;                 // 0x38
    char unk0x50[0x58 - 0x50];
    String_14007A040 sName;                 // 0x58

    Record_14088E200& operator=(Record_14088E200&& tOther);
};

// Move assignment.
// 0x000000014088E200
Record_14088E200& Record_14088E200::operator=(Record_14088E200&& tOther)
{
    n00 = tOther.n00;
    n04 = tOther.n04;
    n08 = tOther.n08;
    n0C = tOther.n0C;
    n10 = tOther.n10;
    n18 = tOther.n18;
    n20 = tOther.n20;
    n28 = tOther.n28;
    n30 = tOther.n30;
    tArray = static_cast<Array_14088E200&&>(tOther.tArray);
    sName.MoveFrom(tOther.sName);
    return *this;
}
