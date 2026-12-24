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

    ~String_140B9EFE0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Result_140156D70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
Result_140156D70* sub_0000000140B9EFE0(Result_140156D70* pOut, String_140B9EFE0* pString);   // 0x0000000140B9EFE0

struct Owner_14146CD00;
String_140B9EFE0* sub_000000014146C8A0(String_140B9EFE0* pOut, Owner_14146CD00* pOwner, void* pSource, int nCount);   // 0x000000014146C8A0

struct Owner_14146CD00
{
    char aUnk00[0x28];
    void* pSource;                          // 0x28
    char aUnk30[0x08];
    int nCount;                             // 0x38
    Result_140156D70 tResult;               // 0x40
    char aUnk50[0x68 - 0x50];
    bool bReady;                            // 0x68
};

// Returns the owner's text as a string, building and converting it first unless it is ready.
// 0x000000014146CD00
String_1400357E0* sub_000000014146CD00(Owner_14146CD00* pThis, String_1400357E0* pOut)
{
    if (!pThis->bReady)
    {
        String_140B9EFE0 tText;
        sub_0000000140B9EFE0(&pThis->tResult, sub_000000014146C8A0(&tText, pThis, pThis->pSource, pThis->nCount));
    }
    sub_000000014005CDB0(pOut, pThis->tResult.pData, pThis->tResult.nSize);
    return pOut;
}
