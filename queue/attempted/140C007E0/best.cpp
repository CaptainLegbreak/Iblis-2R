extern "C" int __cdecl memcmp(const void* p1, const void* p2, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
extern const char g_0000000141568C30[];   // 0x0000000141568C30

// A string built from text; its heap block goes back to the allocator unless it is the local buffer.
struct LocalString_140C007E0 : String_1400357E0
{
    LocalString_140C007E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~LocalString_140C007E0()
    {
        if (!(nCapacity & 0x8000000000000000ull)) 
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft; if (nRight < nLeft) nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
// Text that belongs to someone else.
struct TextView
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    TextView(const char* pTextIn, unsigned long long nLengthIn) : pText(pTextIn), nLength(nLengthIn) {}
    int Compare(TextView tOther) const { return CompareText(pText, nLength, tOther.pText, tOther.nLength); }
    bool operator==(TextView tOther) const { return Compare(tOther) == 0; }
};
struct Error_140C007E0
{
    int nCode;                      // 0x00
    int nPad04;
    char tMessage[1];               // 0x08 (a String_1400357E0)
};

struct Request_140C007E0;
bool sub_0000000140C005F0(Request_140C007E0* pRequest, String_1400357E0* pContentType);   // 0x0000000140C005F0

// Checks the response's content type against the expected one; on a mismatch fills pError and returns false.
// 0x0000000140C007E0
bool sub_0000000140C007E0(Request_140C007E0* pRequest, const String_1400357E0* pExpected, Error_140C007E0* pError)
{
    bool bOk = true; LocalString_140C007E0 tType(g_0000000141568C30, 0);
    if (!sub_0000000140C005F0(pRequest, &tType) || !(TextView(tType.pData, tType.nSize) == TextView(pExpected->pData, pExpected->nSize)))
    {
        bOk = false;
        pError->nCode = 1;
        sub_0000000140084AD0(pError->tMessage, "URL request returned incorrect content type: %s Expected: %s", tType.pData, pExpected->pData);
    }
    return bOk;
}
