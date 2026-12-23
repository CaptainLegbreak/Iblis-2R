// 0x0000000140B4A3C0  TACT: looks a key up in the CDN index, logging the error when the lookup fails
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140BC60B0
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640

struct Key_140B4A3C0
{
    unsigned long long a[2];
};

struct CdnIndex_140B4A3C0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    void* pData;                            // 0x08

    unsigned char sub_0000000140B42770(const Key_140B4A3C0* pKey, bool bFirst, bool bSecond, Key_140B4A3C0* pOut, unsigned long long* pSize, int* pExtra);   // 0x0000000140B42770
};

struct Storage_140B4A3C0
{
    char pad000[0x608];
    CdnIndex_140B4A3C0 tIndex;              // 0x608

    unsigned char Find(const Key_140B4A3C0* pKey, bool bFirst, bool bSecond, Key_140B4A3C0* pOut, unsigned long long* pSize);
};

// 0x0000000140B4A3C0
unsigned char Storage_140B4A3C0::Find(const Key_140B4A3C0* pKey, bool bFirst, bool bSecond, Key_140B4A3C0* pOut, unsigned long long* pSize)
{
    CdnIndex_140B4A3C0* pIndex = &tIndex;
    AcquireSRWLockExclusive(&pIndex->tLock);
    void* pData = pIndex->pData;
    ReleaseSRWLockExclusive(&pIndex->tLock);
    if (pData)
    {
        int nExtra = 0;
        unsigned char nError = pIndex->sub_0000000140B42770(pKey, bFirst, bSecond, pOut, pSize, &nExtra);
        if (nError)
        {
            char szKey[0x28];
            sub_0000000140BC60B0((char*)szKey, (unsigned long long)((void*)0x21), (const unsigned char*)((void*)pKey), 16);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to find key %s in CDN Index. Error (%u): %s", szKey, nError, ((const char* const*)g_0000000141D1C640)[nError]);
            return nError;
        }
    }
    else
    {
        *pOut = *pKey;
        *pSize = 0;
    }
    return 0;
}
