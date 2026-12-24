typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 16, 0);
    return sub_0000000140771CE0(pMemory, nSize, 16, 0);
}

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Array_140EFAD20;
static bool sub_00000001407792A0(Array_140EFAD20* pArray, unsigned int nCount);

struct Array_140EFAD20
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Array_140EFAD20() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Array_140EFAD20()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    __forceinline void Assign(const float* pSource, unsigned int nCount)
    {
        if (pSource && nCount && sub_00000001407792A0(this, nCount))
        {
            nSize = nCount;
            memcpy(pData, pSource, (unsigned long long)nCount * 4);
        }
    }
    __forceinline bool Reserve(unsigned int nNew)
    {
        if (!nCapacity)
        {
            if (!sub_00000001407792A0(this, nNew))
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
            if (!sub_00000001407792A0(this, nGrow))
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
// 0x00000001407792A0
static __declspec(noinline) bool sub_00000001407792A0(Array_140EFAD20* pArray, unsigned int nCount)
{
    void* pData = Reallocate(pArray->pData, (unsigned long long)nCount * 4);
    if (!pData)
        return false;
    pArray->pData = (float*)pData;
    pArray->nCapacity = nCount;
    return true;
}

struct Span_140EFAD20
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
};

struct Object_140EFABB0
{
    char _pad00[0x10];
    unsigned int nInterpolator;             // 0x10
    Span_140EFAD20 tTimes;                  // 0x18
    Span_140EFAD20 tValues;                 // 0x28
    Span_140EFAD20 tKeys;                   // 0x38
};
struct Owner_140EFAD20;
void sub_0000000140EFB4D0(Owner_140EFAD20* pOwner, const Span_140EFAD20* pTimes, const Span_140EFAD20* pValues, const Span_140EFAD20* pKeys);   // 0x0000000140EFB4D0

// 0x0000000140EFABB0
void sub_0000000140EFABB0(Owner_140EFAD20* pOwner, Object_140EFABB0* pObject)
{
    const float* pOldKeys = pObject->tKeys.pData;
    unsigned int nOldKeys = pObject->tKeys.nSize;
    Array_140EFAD20 tKeys;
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
        Span_140EFAD20 tValues = { pObject->tValues.pData, pObject->tValues.nSize };
        Span_140EFAD20 tTimes = { pObject->tTimes.pData, pObject->tTimes.nSize };
        Span_140EFAD20 tNewKeys = { tKeys.pData, tKeys.nSize };
        sub_0000000140EFB4D0(pOwner, &tTimes, &tValues, &tNewKeys);
    }
}
