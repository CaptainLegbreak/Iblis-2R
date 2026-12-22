struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// One cached block: its memory and a second word the cache does not read here.
struct CachedBlock_140F49C10
{
    void* pMemory;              // 0x00
    unsigned long long n08;     // 0x08
};

// The cached blocks of one size class.
struct SizeClass_140F49C10
{
    unsigned int nBlockSize;            // 0x00
    CachedBlock_140F49C10* pBlocks;     // 0x08
    unsigned int nCount;                // 0x10
    unsigned int nCapacity;             // 0x14

    CachedBlock_140F49C10 Pop()
    {
        CachedBlock_140F49C10 tBlock = pBlocks[nCount - 1];
        --nCount;
        return tBlock;
    }
};

struct CriticalSection_140F49C10
{
    void* aData[5];
};

// A cache of freed large blocks in 64 size classes, with a budget of bytes held.
struct BlockCache_140F49C10
{
    SizeClass_140F49C10* pClasses;          // 0x00
    unsigned int nClassCount;               // 0x08
    CriticalSection_140F49C10 tLock;        // 0x10
    unsigned int nUsed;                     // 0x38

    void* Allocate(int nSize);
};

inline void FreeBlock_140F49C10(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 1);
    else
        sub_00000001407E3030(pMemory, 1);
}

template <class T> inline const T& Max_140F49C10(const T& a, const T& b) { return a < b ? b : a; }

// Hands out a block for nSize bytes from its size class: a cached one if there is one, otherwise a new one once the
// budget has room, freeing cached blocks of other classes (larger first, then smaller) to make room. Null when the
// size is past the largest class or no room can be made.
// 0x0000000140F49C10
void* BlockCache_140F49C10::Allocate(int nSize)
{
    float fScaled = (float)(nSize - 512) - 0.5f;
    fScaled = Max_140F49C10(0.0f, fScaled);
    unsigned int nClass = (int)(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fScaled * (1.0f / 1048064.0f)))) * 64.0f);
    if (nClass >= 64)
        return 0;

    SizeClass_140F49C10* pClass = &pClasses[nClass];
    unsigned int nBlockSize = pClass->nBlockSize;
    void* pMemory;
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
    if (pClass->nCount != 0)
    {
        pMemory = pClass->Pop().pMemory;
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
        if (pMemory)
            goto Done;
    }
    else
    {
        bool bRoom = ~nUsed >= nBlockSize;
        if (!bRoom)
        {
            for (unsigned int i = nClass + 1; i < nClassCount; ++i)
            {
                SizeClass_140F49C10* pOther = &pClasses[i];
                while (pOther->nCount != 0)
                {
                    CachedBlock_140F49C10 tBlock = pOther->Pop();
                    if (tBlock.pMemory)
                        FreeBlock_140F49C10(tBlock.pMemory);
                    nUsed -= pOther->nBlockSize;
                    if (~nUsed >= nBlockSize)
                    {
                        bRoom = true;
                        break;
                    }
                }
            }
            if (!bRoom)
            {
                for (int i = (int)nClass - 1; i >= 0; --i)
                {
                    SizeClass_140F49C10* pOther = &pClasses[i];
                    while (pOther->nCount != 0)
                    {
                        CachedBlock_140F49C10 tBlock = pOther->Pop();
                        if (tBlock.pMemory)
                            FreeBlock_140F49C10(tBlock.pMemory);
                        nUsed -= pOther->nBlockSize;
                        if (~nUsed >= nBlockSize)
                        {
                            bRoom = true;
                            break;
                        }
                    }
                }
                if (!bRoom)
                {
                    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
                    pMemory = 0;
                    goto Done;
                }
            }
        }
        nUsed += nBlockSize;
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
    }

    if (nBlockSize == 0)
        pMemory = 0;
    else if (g_0000000141DE7268)
        pMemory = g_0000000141DE7268(nBlockSize, 0x80, 1);
    else
        pMemory = sub_00000001407E2F70(nBlockSize, 0x80, 1);
    if (!pMemory)
    {
        EnterCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
        nUsed -= nBlockSize;
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
    }
Done:
    return pMemory;
}
