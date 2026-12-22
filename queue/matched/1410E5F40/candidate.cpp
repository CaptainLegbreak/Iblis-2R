// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001417BD2C0[];   // 0x00000001417BD2C0

struct Span_1410E5F40
{
    const unsigned int* pData;   // 0x00
    unsigned int nCount;         // 0x08
};

// A span's length on its own.
struct Count_1410E5F40
{
    unsigned int n;
};

struct Array_1410E5F40;
void sub_0000000140F513C0(Array_1410E5F40* pArray, const Span_1410E5F40* pSpan);   // 0x0000000140F513C0

struct Array_1410E5F40
{
    unsigned int* pData;         // 0x00
    unsigned int nCount;         // 0x08
    unsigned int nCapacity;      // 0x0C

    // Copies the span, unless it is empty or a single zero; false when the copy came out short.
    __forceinline bool Assign(const Span_1410E5F40& tSpan)
    {
        nCount = 0;
        Count_1410E5F40 tCount;
        tCount.n = tSpan.nCount;
        if (tSpan.pData && tCount.n != 0 && (tCount.n > 1 || tSpan.pData[0] != 0))
        {
            sub_0000000140F513C0(this, &tSpan);
            return nCount == tSpan.nCount;
        }
        return true;
    }

    __forceinline Span_1410E5F40 View() const
    {
        Span_1410E5F40 tView;
        tView.pData = pData;
        tView.nCount = nCount;
        return tView;
    }
};


struct Object_1410E5F40;
bool sub_00000001410E62F0(Object_1410E5F40* pThis, int nKind, const Span_1410E5F40& tFirst, const Span_1410E5F40& tSecond);   // 0x00000001410E62F0

struct Object_1410E5F40
{
    virtual void Destroy(int nFlags);
    void* p08;                   // 0x08
    void* p10;                   // 0x10
    void* p18;                   // 0x18
    unsigned int n20;            // 0x20
    bool b24;                    // 0x24
    Span_1410E5F40 tExtra;       // 0x28
    void* p38;                   // 0x38
    void* p40;                   // 0x40
    void* p48;                   // 0x48
    void* p50;                   // 0x50
    Array_1410E5F40 tExtraCopy;  // 0x58

    __forceinline bool Init(int nKind, const Span_1410E5F40& tFirst, const Span_1410E5F40& tSecond, const Span_1410E5F40& tSpan)
    {
        if (tSpan.pData && tSpan.nCount)
        {
            if (!tExtraCopy.Assign(tSpan))
                return false;
            _ReadWriteBarrier();   // non-original: the original reads the count again here
            tExtra = tExtraCopy.View();
        }
        return sub_00000001410E62F0(this, nKind, tFirst, tSecond);
    }
};

inline Object_1410E5F40* New_1410E5F40()
{
    Object_1410E5F40* pObject;
    if (g_0000000141DE7268)
        pObject = (Object_1410E5F40*)g_0000000141DE7268(sizeof(Object_1410E5F40), 8, 0);
    else
        pObject = (Object_1410E5F40*)sub_00000001407E2F70(sizeof(Object_1410E5F40), 8, 0);
    if (pObject)
    {
        pObject->p08 = nullptr;
        pObject->p10 = nullptr;
        pObject->p18 = nullptr;
        pObject->n20 = 0;
        pObject->b24 = false;
        pObject->tExtra.pData = nullptr;
        pObject->tExtra.nCount = 0;
        *(const void**)pObject = g_00000001417BD2C0;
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

struct Holder_1410E5F40
{
    Object_1410E5F40* pObject;

    ~Holder_1410E5F40() { Reset(); }
    void Reset()
    {
        if (pObject)
        {
            pObject->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
            pObject = nullptr;
        }
    }
    Object_1410E5F40* Release()
    {
        Object_1410E5F40* p = pObject;
        pObject = nullptr;
        return p;
    }
};

// Creates an object from two equal-length spans and an optional third span it keeps a copy of; returns null when the
// spans do not fit or initialisation fails.
// 0x00000001410E5F40
Object_1410E5F40* sub_00000001410E5F40(int nKind, const Span_1410E5F40& tFirst, const Span_1410E5F40& tSecond, const Span_1410E5F40& tExtra)
{
    if (tFirst.nCount != tSecond.nCount || !tFirst.pData || !tFirst.nCount)
        return nullptr;
    Holder_1410E5F40 tHolder{ New_1410E5F40() };
    if (tHolder.pObject)
    {
        if (tHolder.pObject->Init(nKind, tFirst, tSecond, tExtra))
            return tHolder.Release();
        tHolder.Reset();
    }
    return nullptr;
}
