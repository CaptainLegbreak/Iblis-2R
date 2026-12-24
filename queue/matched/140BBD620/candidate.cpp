// iblis: std:c++17
// Takes the result of a web-credentials request. On success the credentials go into the client; a failure is logged.
// Either way the waiting job of the login service is then finished with an empty callback.
struct IAllocator_415AEB00;
struct IAllocator_415AEB00
{
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Free(void* pMemory) = 0;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                     // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aInline[16];                               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pThis, const char* szText, Param2_1400648B0 nCount);   // 0x00000001400648B0
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct FunctionImplBase_140BBD620
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Function_14007FF80() { nValue = 1; }
    FunctionImplBase_140BBD620* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_140BBD620*)(nValue & ~1ull) : (FunctionImplBase_140BBD620*)this;
    }
    ~Function_14007FF80()
    {
        FunctionImplBase_140BBD620* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Owner_14107C990
{
    void sub_000000014107C990(unsigned int nId, const Function_14007FF80& tCallback);   // 0x000000014107C990
};

extern unsigned long long g_00000001418AEB48;   // 0x00000001418AEB48

struct Node_140BBD620
{
    Node_140BBD620* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    Owner_14107C990* pValue;                        // 0x10
};
struct Interface_140BBD620
{
    char pad0000[0x38];
    unsigned long long nBuckets;                    // 0x38
    Node_140BBD620** ppBuckets;                     // 0x40
    char pad0048[0x60];
    unsigned int nLoginJob;                         // 0xA8
    char pad00AC[0x5081A0 - 0xAC];
    String_1400357E0 tCredentials;                  // 0x5081A0
};

inline unsigned long long HashKey_140BBD620(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}
__forceinline Owner_14107C990* GetService_140BBD620(const Interface_140BBD620* pMap)
{
    const unsigned long long nKey = g_00000001418AEB48;
    const unsigned long long nIndex = HashKey_140BBD620(nKey) & (pMap->nBuckets - 1); Node_140BBD620* pNode = pMap->ppBuckets[nIndex];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

// 0x0000000140BBD620
void sub_0000000140BBD620(Interface_140BBD620* pThis, int nError, String_1400357E0 tCredentials)
{
    if (nError == 0)
        sub_00000001400648B0(&pThis->tCredentials, tCredentials.pData, Param2_1400648B0{ tCredentials.nSize });
    else
        sub_0000000140B57020("BGSInterface", 4, "<>", 0, "Failed to generate web credentials for D2R Services Login. [Error %d]", nError);
    GetService_140BBD620(pThis)->sub_000000014107C990(pThis->nLoginJob, Function_14007FF80());
}
