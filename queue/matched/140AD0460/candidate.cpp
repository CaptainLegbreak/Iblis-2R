// 0x0000000140AD0460  TACT: looks a key up in the CDN index, logging the error when the lookup fails
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x0000000140B57020
long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10
extern const char* g_0000000141C2D480[];   // 0x0000000141C2D480

struct Key_140AD0460
{
    unsigned long long a[2];
};

struct CdnIndex_140AD0460
{
    _RTL_SRWLOCK tLock;                     // 0x00
    void* pData;                            // 0x08

    unsigned char sub_0000000140AC87B0(const Key_140AD0460* pKey, bool bFirst, bool bSecond, Key_140AD0460* pOut, unsigned long long* pSize, int* pExtra);   // 0x0000000140AC87B0
};

struct Storage_140AD0460
{
    char pad000[0x608];
    CdnIndex_140AD0460 tIndex;              // 0x608

    unsigned char Find(const Key_140AD0460* pKey, bool bFirst, bool bSecond, Key_140AD0460* pOut, unsigned long long* pSize);
};

// 0x0000000140AD0460
unsigned char Storage_140AD0460::Find(const Key_140AD0460* pKey, bool bFirst, bool bSecond, Key_140AD0460* pOut, unsigned long long* pSize)
{
    CdnIndex_140AD0460* pIndex = &tIndex;
    AcquireSRWLockExclusive(&pIndex->tLock);
    void* pData = pIndex->pData;
    ReleaseSRWLockExclusive(&pIndex->tLock);
    if (pData)
    {
        int nExtra = 0;
        unsigned char nError = pIndex->sub_0000000140AC87B0(pKey, bFirst, bSecond, pOut, pSize, &nExtra);
        if (nError)
        {
            char szKey[0x28];
            sub_0000000140B4BD10((char*)szKey, (unsigned long long)((void*)0x21), (const unsigned char*)((void*)pKey), 16);
            sub_0000000140B57020("tact", 4, "<>", 0, "Failed to find key %s in CDN Index. Error (%u): %s", szKey, nError, ((const char* const*)g_0000000141C2D480)[nError]);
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
