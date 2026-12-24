struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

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

struct String_1400357E0 {char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
struct String_14007E2E0:String_1400357E0 {char local[16];};
String_14007E2E0* sub_000000014007E2E0(String_14007E2E0* p,String_1400357E0* q);   // 0x000000014007E2E0

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 256-character local buffer.
struct LongString_14007E540
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x100];                    // 0x18

    void ConstructFrom(LongString_14007E540& tOther)
    {
        sub_000000014007E2E0(reinterpret_cast<String_14007E2E0*>(this), reinterpret_cast<String_1400357E0*>(&tOther));
    }
    void Assign(LongString_14007E540& tOther)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tOther));
    }
};

struct OptionalString_14007E540
{
    LongString_14007E540 tValue;            // 0x00
    bool bHasValue;                         // 0x118

    void Reset()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        bHasValue = false;
    }
};

// Swaps two optional strings.
// 0x000000014007E540
void sub_000000014007E540(OptionalString_14007E540* pLeft, OptionalString_14007E540* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        LongString_14007E540 tTemp;
        tTemp.ConstructFrom(pLeft->tValue);
        pLeft->tValue.Assign(pRight->tValue);
        pRight->tValue.Assign(tTemp);
        if ((tTemp.nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = tTemp.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    else if (pLeft->bHasValue)
    {
        pRight->tValue.ConstructFrom(pLeft->tValue);
        pRight->bHasValue = true;
        pLeft->Reset();
    }
    else if (pRight->bHasValue)
    {
        pLeft->tValue.ConstructFrom(pRight->tValue);
        pLeft->bHasValue = true;
        pRight->Reset();
    }
}
