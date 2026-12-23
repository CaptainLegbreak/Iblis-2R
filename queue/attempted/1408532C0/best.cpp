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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0
unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400

// FNV-1a over a terminated text; its first step is inlined here, the rest recurses.
inline unsigned int Hash_1408532C0(const char* szText, unsigned int nHash)
{
    return *szText ? sub_00000001402C2400(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_14064ACE0;
void* sub_0000000140BBD990(Registry_14064ACE0* pRegistry, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140BBD990
void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0
extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path_1408532C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    // 0x18 room for 0x9A characters and the terminator, as words so no stack cookie guards it
    unsigned long long q18, q20, q28, q30, q38, q40, q48, q50, q58, q60, q68, q70, q78, q80, q88, q90, q98, qA0, qA8, qB0;
};

// A hash node: the chain link, then the key's text and length.
struct Node_1408532C0
{
    Node_1408532C0* pNext;          // 0x00
    const char* pKey;               // 0x08
    unsigned long long nKeyLength;  // 0x10
};

extern unsigned long long g_0000000141D0B5F0;   // 0x0000000141D0B5F0 bucket count
extern Node_1408532C0** g_0000000141D0B5F8;     // 0x0000000141D0B5F8 buckets
extern unsigned long long g_0000000141D0B600;   // 0x0000000141D0B600 node count
extern float g_0000000141D0B608;                // 0x0000000141D0B608 most nodes per bucket

// Rebuilds the path table's buckets: a power of two (at least 8) big enough for the requested count and the load
// limit. Every node is rehashed by its key, lower-cased with backslashes turned into slashes.
// 0x00000001408532C0
void sub_00000001408532C0(void* pUnused, unsigned long long nMinBuckets)
{
    float fCount = (float)g_0000000141D0B600;
    float fMaxLoad = g_0000000141D0B608;
    unsigned long long nNeeded = (unsigned long long)(fCount / fMaxLoad);
    if (fCount > (float)nNeeded * fMaxLoad)
        ++nNeeded;
    if (nNeeded < nMinBuckets)
        nNeeded = nMinBuckets;
    unsigned long long nBuckets = 8;
    while (nBuckets < nNeeded)
        nBuckets += nBuckets;
    if (nBuckets == g_0000000141D0B5F0 && g_0000000141D0B5F8)
        return;

    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    Node_1408532C0** ppNew = (Node_1408532C0**)sub_0000000140BBD990(g_0000000141D0B5E0, 8, nBuckets * 8);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNew[i] = nullptr;

    Node_1408532C0** ppOld = g_0000000141D0B5F8;
    _ReadWriteBarrier();
    if (ppOld)
    {
        for (unsigned long long nBucket = 0; nBucket < g_0000000141D0B5F0; ++nBucket)
        {
            Node_1408532C0* pNode = ppOld[nBucket];
            _ReadWriteBarrier();   // non-original: keeps the stores around it apart
            while (pNode)
            {
                struct W_nLength_7 { unsigned long long v; }; W_nLength_7 w_nLength; w_nLength.v = pNode->nKeyLength; unsigned long long& nLength = w_nLength.v;
                const char* pKey = pNode->pKey;

                Path_1408532C0 tPath;
                tPath.nSize = 0;
                tPath.pData = (char*)&tPath.q18;
                tPath.pData[0] = 0;
                tPath.nCapacity = 0x800000000000009AULL;
                sub_000000014005CEC0((String_140035890*)&tPath, nLength);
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

                unsigned long long nHash = Hash_1408532C0(tPath.pData, (unsigned int)tPath.nSize);

                if (!(tPath.nCapacity & 0x8000000000000000ULL))
                {
                    char* pData = tPath.pData;
                    sub_0000000140BB4BD0()->Free(pData);
                }

                struct W_pNext_13 { Node_1408532C0* v; }; W_pNext_13 w_pNext; w_pNext.v = pNode->pNext;
                unsigned long long nSlot = (nBuckets - 1) & nHash;
                pNode->pNext = ppNew[nSlot];
                ppNew[nSlot] = pNode;
                pNode = w_pNext.v;
            }
            ppOld = g_0000000141D0B5F8;
        }
    }

    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    sub_0000000140BBDAF0(g_0000000141D0B5E0, ppOld);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    g_0000000141D0B5F8 = ppNew;
    g_0000000141D0B5F0 = nBuckets;
}
