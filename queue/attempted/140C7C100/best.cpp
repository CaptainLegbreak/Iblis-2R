extern "C" int __cdecl memcmp(const void* p1, const void* p2, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// A string built from text; its heap block goes back to the allocator unless it is the local buffer.
struct LocalString_140C7C100 : String_140035890
{
    LocalString_140C7C100(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~LocalString_140C7C100()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pData);
    }
};

inline int Compare_140C7C100(const String_140035890& tLeft, const String_140035890& tRight)
{
    unsigned long long nCount = tRight.nSize;
    if (nCount >= tLeft.nSize)
        nCount = tLeft.nSize;
    if (nCount)
    {
        int nResult = memcmp(tLeft.pData, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)(tLeft.nSize - tRight.nSize);
}

struct Error_140C7C100
{
    int nCode;                      // 0x00
    int nPad04;
    char tMessage[1];               // 0x08 (a String_140035890)
};

struct Request_140C7C100;
bool sub_0000000140C7BF10(Request_140C7C100* pRequest, String_140035890* pContentType);   // 0x0000000140C7BF10

// Checks the response's content type against the expected one; on a mismatch fills pError and returns false.
// 0x0000000140C7C100
bool sub_0000000140C7C100(Request_140C7C100* pRequest, const String_140035890* pExpected, Error_140C7C100* pError)
{
    bool bOk = true;
    LocalString_140C7C100 tType(g_00000001415F6C40, 0);
    if (!sub_0000000140C7BF10(pRequest, &tType) || Compare_140C7C100(tType, *pExpected) != 0)
    {
        pError->nCode = 1;
        sub_000000014005EDE0(pError->tMessage, "URL request returned incorrect content type: %s Expected: %s", tType.pData, pExpected->pData);
        bOk = false;
    }
    return bOk;
}
