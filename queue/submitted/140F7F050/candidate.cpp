// Changes how many values each element of the owner's object carries: when the object's width differs from the
// owner's, its value rows (and its key rows, two per value row) are copied into new arrays of the new width and
// handed back to the owner, then the object's listeners are told.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Array_140F7F050;
static __declspec(noinline) bool sub_00000001407EA3C0(Array_140F7F050* pArray, unsigned int nCount);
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
    __forceinline void Resize(unsigned int nNew)
    {
        if (!nNew || sub_00000001407EA3C0(this, nNew))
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

struct Listeners_140F7F050
{
    void sub_0000000140F7FB50(void* pArgument);   // 0x0000000140F7FB50
};

struct Object_140F7F050
{
    char _pad00[0x14];
    unsigned int nWidth;                    // 0x14
    Span_140F7F050 tTimes;                  // 0x18
    Span_140F7F050 tValues;                 // 0x28
    Span_140F7F050 tKeys;                   // 0x38
    char _pad48[0x68 - 0x48];
    Listeners_140F7F050 tListeners;         // 0x68
};

struct Owner_140F7F050
{
    char _pad000[0x144];
    unsigned int nWidth;                    // 0x144
};

struct Layout_1047DD0{char prefix[0x14];unsigned kind;char gap18[8];unsigned count;char gap24[12];unsigned first;char gap34[12];unsigned second;};
template<unsigned N>static inline bool Valid_1047DD0(const Layout_1047DD0*p){unsigned first=p->first,second=p->second;unsigned x=first/N,y=second/N;return p->count==x && (!y||y==2*x) && x*N==first && y*N==second;}
// 0x0000000141047DD0
static __declspec(noinline) bool sub_0000000141047DD0(const Layout_1047DD0*p){switch(p->kind){case 1:return Valid_1047DD0<1>(p);case 2:return Valid_1047DD0<2>(p);case 3:return Valid_1047DD0<3>(p);case 4:return Valid_1047DD0<4>(p);default:return false;}}

void sub_0000000140F7C070(const float* pSource, unsigned int nSourceWidth, float* pTarget, unsigned int nTargetWidth, unsigned int nRows);   // 0x0000000140F7C070
void sub_0000000140F7F800(Owner_140F7F050* pOwner, const Span_140F7F050* pTimes, const Span_140F7F050* pValues, const Span_140F7F050* pKeys);   // 0x0000000140F7F800

// 0x0000000140F7F050
void sub_0000000140F7F050(Owner_140F7F050* pOwner, Object_140F7F050* pObject)
{
    bool bChanged = false;
    Array_140F7F050 tValues;
    Array_140F7F050 tKeys;
    unsigned int nNew = pOwner->nWidth;
    unsigned int nOld = pObject->nWidth;
    if (nNew == nOld && sub_0000000141047DD0((const Layout_1047DD0*)pObject))
        return;
    unsigned int nRows = pObject->tTimes.nSize;
    if (nRows)
    {
        unsigned int nTotal = nRows * nNew;
        if (pObject->tValues.nSize != nTotal)
        {
            tValues.Resize(nTotal);
            sub_0000000140F7C070(pObject->tValues.pData, nOld, tValues.pData, nNew, nRows);
            bChanged = true;
        }
        if (pObject->tKeys.nSize)
        {
            unsigned int nKeys = nTotal * 2;
            if (pObject->tKeys.nSize != nKeys)
            {
                tKeys.Resize(nKeys);
                sub_0000000140F7C070(pObject->tKeys.pData, nOld, tKeys.pData, nNew, nRows * 2);
                bChanged = true;
            }
        }
        // non-original: an empty test that only raises how often the key count counts as used, which decides its register
        if (tKeys.nSize) { _ReadWriteBarrier(); }
        if (bChanged)
        {
            Span_140F7F050 tTimes = { pObject->tTimes.pData, pObject->tTimes.nSize };
            Span_140F7F050 tNewKeys = { tKeys.pData, tKeys.nSize };
            Span_140F7F050 tNewValues = { tValues.pData, tValues.nSize };
            sub_0000000140F7F800(pOwner, &tTimes, &tNewValues, &tNewKeys);
        }
    }
    pObject->nWidth = nNew;
    pObject->tListeners.sub_0000000140F7FB50(pObject);
}
