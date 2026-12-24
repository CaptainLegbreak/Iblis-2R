// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001416CFCF8[];   // 0x00000001416CFCF8

struct Span_141061C70
{
    const unsigned int* pData;   // 0x00
    unsigned int nCount;         // 0x08
};

// A span's length on its own.
struct Count_141061C70
{
    unsigned int n;
};

struct Array_141061C70;
void sub_0000000140ECD090(Array_141061C70* pArray, const Span_141061C70* pSpan);   // 0x0000000140ECD090

struct Array_141061C70
{
    unsigned int* pData;         // 0x00
    unsigned int nCount;         // 0x08
    unsigned int nCapacity;      // 0x0C

    // Copies the span, unless it is empty or a single zero; false when the copy came out short.
    __forceinline bool Assign(const Span_141061C70& tSpan)
    {
        nCount = 0;
        Count_141061C70 tCount;
        tCount.n = tSpan.nCount;
        if (tSpan.pData && tCount.n != 0 && (tCount.n > 1 || tSpan.pData[0] != 0))
        {
            sub_0000000140ECD090(this, &tSpan);
            return nCount == tSpan.nCount;
        }
        return true;
    }

    __forceinline Span_141061C70 View() const
    {
        Span_141061C70 tView;
        tView.pData = pData;
        tView.nCount = nCount;
        return tView;
    }
};


struct Object_141061C70;
bool sub_0000000141062020(Object_141061C70* pThis, int nKind, const Span_141061C70& tFirst, const Span_141061C70& tSecond);   // 0x0000000141062020

struct Object_141061C70
{
    virtual void Destroy(int nFlags);
    void* p08;                   // 0x08
    void* p10;                   // 0x10
    void* p18;                   // 0x18
    unsigned int n20;            // 0x20
    bool b24;                    // 0x24
    Span_141061C70 tExtra;       // 0x28
    void* p38;                   // 0x38
    void* p40;                   // 0x40
    void* p48;                   // 0x48
    void* p50;                   // 0x50
    Array_141061C70 tExtraCopy;  // 0x58

    __forceinline bool Init(int nKind, const Span_141061C70& tFirst, const Span_141061C70& tSecond, const Span_141061C70& tSpan)
    {
        if (tSpan.pData && tSpan.nCount)
        {
            if (!tExtraCopy.Assign(tSpan))
                return false;
            _ReadWriteBarrier();   // non-original: the original reads the count again here
            tExtra = tExtraCopy.View();
        }
        return sub_0000000141062020(this, nKind, tFirst, tSecond);
    }
};

inline Object_141061C70* New_141061C70()
{
    Object_141061C70* pObject;
    if (g_0000000141CF8060)
        pObject = (Object_141061C70*)g_0000000141CF8060(sizeof(Object_141061C70), 8, 0);
    else
        pObject = (Object_141061C70*)sub_0000000140771E50(sizeof(Object_141061C70), 8, 0);
    if (pObject)
    {
        pObject->p08 = nullptr;
        pObject->p10 = nullptr;
        pObject->p18 = nullptr;
        pObject->n20 = 0;
        pObject->b24 = false;
        pObject->tExtra.pData = nullptr;
        pObject->tExtra.nCount = 0;
        *(const void**)pObject = g_00000001416CFCF8;
        pObject->p38 = nullptr;
        pObject->p40 = nullptr;
        pObject->p48 = nullptr;
        pObject->p50 = nullptr;
        pObject->tExtraCopy.pData = nullptr;
        pObject->tExtraCopy.nCount = 0;
        pObject->tExtraCopy.nCapacity = 0;
    }
    return pObject;
}

struct Holder_141061C70
{
    Object_141061C70* pObject;

    ~Holder_141061C70() { Reset(); }
    void Reset()
    {
        if (pObject)
        {
            pObject->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
            pObject = nullptr;
        }
    }
    Object_141061C70* Release()
    {
        Object_141061C70* p = pObject;
        pObject = nullptr;
        return p;
    }
};

// Creates an object from two equal-length spans and an optional third span it keeps a copy of; returns null when the
// spans do not fit or initialisation fails.
// 0x0000000141061C70
Object_141061C70* sub_0000000141061C70(int nKind, const Span_141061C70& tFirst, const Span_141061C70& tSecond, const Span_141061C70& tExtra)
{
    if (tFirst.nCount != tSecond.nCount || !tFirst.pData || !tFirst.nCount)
        return nullptr;
    Holder_141061C70 tHolder{ New_141061C70() };
    if (tHolder.pObject)
    {
        if (tHolder.pObject->Init(nKind, tFirst, tSecond, tExtra))
            return tHolder.Release();
        tHolder.Reset();
    }
    return nullptr;
}
