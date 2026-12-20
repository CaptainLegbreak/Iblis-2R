struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140C19CB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x10];                     // 0x18

    ~String_140C19CB0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Result_14008DF30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
Result_14008DF30* sub_0000000140C19CB0(Result_14008DF30* pOut, String_140C19CB0* pString);   // 0x0000000140C19CB0

struct Owner_1414FB330;
String_140C19CB0* sub_00000001414FAED0(String_140C19CB0* pOut, Owner_1414FB330* pOwner, void* pSource, int nCount);   // 0x00000001414FAED0

struct Owner_1414FB330
{
    char aUnk00[0x28];
    void* pSource;                          // 0x28
    char aUnk30[0x08];
    int nCount;                             // 0x38
    Result_14008DF30 tResult;               // 0x40
    char aUnk50[0x68 - 0x50];
    bool bReady;                            // 0x68
};

// Returns the owner's text as a string, building and converting it first unless it is ready.
// 0x00000001414FB330
String_140035890* sub_00000001414FB330(Owner_1414FB330* pThis, String_140035890* pOut)
{
    if (!pThis->bReady)
    {
        String_140C19CB0 tText;
        sub_0000000140C19CB0(&pThis->tResult, sub_00000001414FAED0(&tText, pThis, pThis->pSource, pThis->nCount));
    }
    sub_000000014005CDA0(pOut, pThis->tResult.pData, pThis->tResult.nSize);
    return pOut;
}
