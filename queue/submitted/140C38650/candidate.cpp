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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                     // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aInline[16];                               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pThis, const char* szText, Param2_140069E00 nCount);   // 0x0000000140069E00
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct FunctionImplBase_140C38650
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Function_14008F8C0() { nValue = 1; }
    FunctionImplBase_140C38650* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_140C38650*)(nValue & ~1ull) : (FunctionImplBase_140C38650*)this;
    }
    ~Function_14008F8C0()
    {
        FunctionImplBase_140C38650* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Owner_141100D60
{
    void sub_0000000141100D60(unsigned int nId, const Function_14008F8C0& tCallback);   // 0x0000000141100D60
};

extern unsigned long long g_000000014199DB28;   // 0x000000014199DB28

struct Node_140C38650
{
    Node_140C38650* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    Owner_141100D60* pValue;                        // 0x10
};
struct Interface_140C38650
{
    char pad0000[0x38];
    unsigned long long nBuckets;                    // 0x38
    Node_140C38650** ppBuckets;                     // 0x40
    char pad0048[0x60];
    unsigned int nLoginJob;                         // 0xA8
    char pad00AC[0x5081A0 - 0xAC];
    String_140035890 tCredentials;                  // 0x5081A0
};

inline unsigned long long HashKey_140C38650(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}
__forceinline Owner_141100D60* GetService_140C38650(const Interface_140C38650* pMap)
{
    const unsigned long long nKey = g_000000014199DB28;
    const unsigned long long nIndex = HashKey_140C38650(nKey) & (pMap->nBuckets - 1); Node_140C38650* pNode = pMap->ppBuckets[nIndex];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

// 0x0000000140C38650
void sub_0000000140C38650(Interface_140C38650* pThis, int nError, String_140035890 tCredentials)
{
    if (nError == 0)
        sub_0000000140069E00(&pThis->tCredentials, tCredentials.pData, Param2_140069E00{ tCredentials.nSize });
    else
        sub_0000000140BD1C10("BGSInterface", 4, "<>", 0, "Failed to generate web credentials for D2R Services Login. [Error %d]", nError);
    GetService_140C38650(pThis)->sub_0000000141100D60(pThis->nLoginJob, Function_14008F8C0());
}
