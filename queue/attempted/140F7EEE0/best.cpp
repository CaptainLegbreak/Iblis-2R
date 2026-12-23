typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 16, 0);
    return sub_00000001407E2E00(pMemory, nSize, 16, 0);
}

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Array_140F7F050;
static bool sub_00000001407EA3C0(Array_140F7F050* pArray, unsigned int nCount);

struct Array_140F7F050
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Array_140F7F050() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Array_140F7F050()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    __forceinline void Assign(const float* pSource, unsigned int nCount)
    {
        if (pSource && nCount && sub_00000001407EA3C0(this, nCount))
        {
            nSize = nCount;
            memcpy(pData, pSource, (unsigned long long)nCount * 4);
        }
    }
    __forceinline bool Reserve(unsigned int nNew)
    {
        if (!nCapacity)
        {
            if (!sub_00000001407EA3C0(this, nNew))
                return false;
        }
        else if (nNew > nCapacity)
        {
            unsigned int nGrow;
            if (!nNew)
                nGrow = nNew + 8;
            else
            {
                nGrow = nNew + 8 + (nNew >> 1);
                if (nGrow < nNew)
                    return false;
            }
            if (!sub_00000001407EA3C0(this, nGrow))
                return false;
        }
        return true;
    }
    __forceinline void Resize(unsigned int nNew)
    {
        if (nNew <= nSize || Reserve(nNew))
            nSize = nNew;
    }
};

// Resizes the array's storage to nCount entries of 4 bytes.
// 0x00000001407EA3C0
static __declspec(noinline) bool sub_00000001407EA3C0(Array_140F7F050* pArray, unsigned int nCount)
{
    void* pData = Reallocate(pArray->pData, (unsigned long long)nCount * 4);
    if (!pData)
        return false;
    pArray->pData = (float*)pData;
    pArray->nCapacity = nCount;
    return true;
}

struct Span_140F7F050
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
};

struct Object_140F7EEE0
{
    char _pad00[0x10];
    unsigned int nInterpolator;             // 0x10
    Span_140F7F050 tTimes;                  // 0x18
    Span_140F7F050 tValues;                 // 0x28
    Span_140F7F050 tKeys;                   // 0x38
};
struct Owner_140F7F050;
void sub_0000000140F7F800(Owner_140F7F050* pOwner, const Span_140F7F050* pTimes, const Span_140F7F050* pValues, const Span_140F7F050* pKeys);   // 0x0000000140F7F800

// 0x0000000140F7EEE0
void sub_0000000140F7EEE0(Owner_140F7F050* pOwner, Object_140F7EEE0* pObject)
{
    const float* pOldKeys = pObject->tKeys.pData;
    unsigned int nOldKeys = pObject->tKeys.nSize;
    Array_140F7F050 tKeys;
    tKeys.Assign(pOldKeys, nOldKeys);
    if (pObject->nInterpolator >= 2)
    {
        if (pObject->nInterpolator != 2)
            return;
        unsigned int nOld = tKeys.nSize;
        unsigned int nNew = pObject->tValues.nSize * 2;
        if (nOld == nNew)
            return;
        tKeys.Resize(nNew);
        memset(tKeys.pData + nOld, 0, (unsigned long long)nNew * 4);
    }
    else
        tKeys.nSize = 0;
    {
        Span_140F7F050 tValues = { pObject->tValues.pData, pObject->tValues.nSize };
        Span_140F7F050 tTimes = { pObject->tTimes.pData, pObject->tTimes.nSize };
        Span_140F7F050 tNewKeys = { tKeys.pData, tKeys.nSize };
        sub_0000000140F7F800(pOwner, &tTimes, &tValues, &tNewKeys);
    }
}
