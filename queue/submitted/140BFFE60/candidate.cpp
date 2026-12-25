struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_0000000140B53460(const char* szText);   // 0x0000000140B53460
struct Login_140BFFE60
{
    char pad000[0x18];
    int nState;                             // 0x18
    unsigned long long nError;              // 0x20
    unsigned long long nAccountHigh;        // 0x28
    unsigned long long nAccountLow;         // 0x30
    unsigned long long nGameAccountHigh;    // 0x38
    unsigned long long nGameAccountLow;     // 0x40
};

// Keeps the error, marks the login as failed and logs it with both account ids.
// 0x0000000140BFFE60
void sub_0000000140BFFE60(Login_140BFFE60* pLogin, unsigned long long nError, const char* szError)
{
    pLogin->nError = nError;
    pLogin->nState = 2;
    sub_0000000140B53460(String_0000000140B47220("Error %lu: %s|account=%lu:%lu|game account=%lu:%lu\n", nError, szError, pLogin->nAccountHigh, pLogin->nAccountLow, pLogin->nGameAccountHigh, pLogin->nGameAccountLow).pData);
}
