extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CEA0(String_1400357E0* pString, unsigned long long nRequired);   // 0x000000014005CEA0
unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320

// FNV-1a over a terminated text; its first step is inlined here, the rest recurses.
inline unsigned int Hash_1407E2110(const char* szText, unsigned int nHash)
{
    return *szText ? sub_0000000140279320(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_1405DB530;
void* sub_0000000140B43680(Registry_1405DB530* pRegistry, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140B43680
void sub_0000000140B437E0(Registry_1405DB530* pRegistry, void* pEntry);   // 0x0000000140B437E0
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern char g_0000000141C1C418[];   // 0x0000000141C1C418

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path_1407E2110
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    // 0x18 room for 0x9A characters and the terminator, as words so no stack cookie guards it
    unsigned long long q18, q20, q28, q30, q38, q40, q48, q50, q58, q60, q68, q70, q78, q80, q88, q90, q98, qA0, qA8, qB0;
};

// A hash node: the chain link, then the key's text and length.
struct Node_1407E2110
{
    Node_1407E2110* pNext;          // 0x00
    const char* pKey;               // 0x08
    unsigned long long nKeyLength;  // 0x10
};

extern unsigned long long g_0000000141C1C420;   // 0x0000000141C1C420 bucket count
extern Node_1407E2110** g_0000000141C1C428;     // 0x0000000141C1C428 buckets
extern unsigned long long g_0000000141C1C430;   // 0x0000000141C1C430 node count
extern float g_0000000141C1C438;                // 0x0000000141C1C438 most nodes per bucket

// Rebuilds the path table's buckets: a power of two (at least 8) big enough for the requested count and the load
// limit. Every node is rehashed by its key, lower-cased with backslashes turned into slashes.
// 0x00000001407E2110
void sub_00000001407E2110(void* pUnused, unsigned long long nMinBuckets)
{
    float fCount = (float)g_0000000141C1C430;
    float fMaxLoad = g_0000000141C1C438;
    unsigned long long nNeeded = (unsigned long long)(fCount / fMaxLoad);
    if (fCount > (float)nNeeded * fMaxLoad)
        ++nNeeded;
    if (nNeeded < nMinBuckets)
        nNeeded = nMinBuckets;
    unsigned long long nBuckets = 8;
    while (nBuckets < nNeeded)
        nBuckets += nBuckets;
    if (nBuckets == g_0000000141C1C420 && g_0000000141C1C428)
        return;

    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
    Node_1407E2110** ppNew = (Node_1407E2110**)sub_0000000140B43680(g_0000000141C1C410, 8, nBuckets * 8);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNew[i] = nullptr;

    Node_1407E2110** ppOld = g_0000000141C1C428;
    _ReadWriteBarrier();
    if (ppOld)
    {
        for (unsigned long long nBucket = 0; nBucket < g_0000000141C1C420; ++nBucket)
        {
            Node_1407E2110* pNode = ppOld[nBucket];
            _ReadWriteBarrier();   // non-original: keeps the stores around it apart
            while (pNode)
            {
                struct W_nLength_7 { unsigned long long v; }; W_nLength_7 w_nLength; w_nLength.v = pNode->nKeyLength; unsigned long long& nLength = w_nLength.v;
                const char* pKey = pNode->pKey;

                Path_1407E2110 tPath;
                tPath.nSize = 0;
                tPath.pData = (char*)&tPath.q18;
                tPath.pData[0] = 0;
                tPath.nCapacity = 0x800000000000009AULL;
                sub_000000014005CEA0((String_1400357E0*)&tPath, nLength);
                if (nLength)
                    memcpy(tPath.pData, pKey, nLength);
                tPath.pData[nLength] = 0;
                tPath.nSize = nLength;

                char* pEnd = tPath.pData + nLength;
                for (char* p = tPath.pData; p != pEnd; ++p)
                {
                    unsigned char c = *p;
                    unsigned char cLower = (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 32) : c;
                    *p = cLower == '\\' ? '/' : cLower;
                }

                unsigned long long nHash = Hash_1407E2110(tPath.pData, (unsigned int)tPath.nSize);

                if (!(tPath.nCapacity & 0x8000000000000000ULL))
                {
                    char* pData = tPath.pData;
                    sub_0000000140B3AC60()->Free(pData);
                }

                struct W_pNext_13 { Node_1407E2110* v; }; W_pNext_13 w_pNext; w_pNext.v = pNode->pNext;
                unsigned long long nSlot = (nBuckets - 1) & nHash;
                pNode->pNext = ppNew[nSlot];
                ppNew[nSlot] = pNode;
                pNode = w_pNext.v;
            }
            ppOld = g_0000000141C1C428;
        }
    }

    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
    sub_0000000140B437E0(g_0000000141C1C410, ppOld);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141C1C418);
    g_0000000141C1C428 = ppNew;
    g_0000000141C1C420 = nBuckets;
}
