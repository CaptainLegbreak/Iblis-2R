struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140B9EFE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x10];                     // 0x18
};

struct Text_140156D70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    ~Text_140156D70()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Result_140156D70;
void sub_0000000140118C00(Text_140156D70* pText, Result_140156D70* pOut);   // 0x0000000140118C00

// Moves the string into an owned text (copying it when it lives in its local buffer) and converts it into the result.
// 0x0000000140B9EFE0
Result_140156D70* sub_0000000140B9EFE0(Result_140156D70* pOut, String_140B9EFE0* pString)
{
    Text_140156D70 tText;
    tText.bOwned = true;
    if (pString->nCapacity >= 0)
    {
        tText.pData = pString->pData;
        tText.nSize = pString->nSize;
        tText.nCapacity = pString->nCapacity & 0x7FFFFFFFFFFFFFFF;
        pString->nSize = 0;
        pString->pData = pString->aBuffer;
        pString->nCapacity = (long long)0x800000000000000F;
        pString->pData[0] = 0;
    }
    else
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&tText), pString->pData, pString->nSize);
    }
    sub_0000000140118C00(&tText, pOut);
    return pOut;
}
