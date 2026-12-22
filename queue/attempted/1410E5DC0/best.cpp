// iblis: std:c++17
// Creates an object from two equal-length spans and an optional third span it keeps a copy of; returns null when the spans do not fit or initialisation fails.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001417BD2D8[];   // 0x00000001417BD2D8

struct Span_1410E5DC0
{
    const unsigned int* pData;   // 0x00
    unsigned int nCount;         // 0x08
};

struct Array_1410E5DC0
{
    unsigned int* pData;         // 0x00
    unsigned int nCount;         // 0x08
    unsigned int nCapacity;      // 0x0C
};

void sub_0000000140F513C0(Array_1410E5DC0* pArray, const Span_1410E5DC0* pSpan);   // 0x0000000140F513C0

struct Object_1410E5DC0
{
    virtual void Destroy(int nFlags);
    void* p08;                   // 0x08
    void* p10;                   // 0x10
    void* p18;                   // 0x18
    unsigned int n20;            // 0x20
    bool b24;                    // 0x24
    Span_1410E5DC0 tExtra;       // 0x28
    void* p38;                   // 0x38
    void* p40;                   // 0x40
    void* p48;                   // 0x48
    void* p50;                   // 0x50
    Array_1410E5DC0 tExtraCopy;  // 0x58

    bool SetExtra(const Span_1410E5DC0& tSpan)
    {
        *(volatile unsigned int*)&tExtraCopy.nCount = 0;
        if (tSpan.pData && tSpan.nCount && (tSpan.nCount > 1 || tSpan.pData[0] != 0))
        {
            sub_0000000140F513C0(&tExtraCopy, &tSpan);
            if (tSpan.nCount != tExtraCopy.nCount)
                return false;
        }
        Span_1410E5DC0 tView;
        tView.pData = tExtraCopy.pData;
        tView.nCount = tExtraCopy.nCount;
        tExtra = tView;
        return true;
    }
};

bool sub_00000001410E6650(Object_1410E5DC0* pThis, int nKind, const Span_1410E5DC0& tFirst, const Span_1410E5DC0& tSecond);   // 0x00000001410E6650

inline Object_1410E5DC0* New_1410E5DC0()
{
    Object_1410E5DC0* pObject;
    if (g_0000000141DE7268)
        pObject = (Object_1410E5DC0*)g_0000000141DE7268(sizeof(Object_1410E5DC0), 8, 0);
    else
        pObject = (Object_1410E5DC0*)sub_00000001407E2F70(sizeof(Object_1410E5DC0), 8, 0);
    if (pObject)
    {
        pObject->p08 = nullptr;
        pObject->p10 = nullptr;
        pObject->p18 = nullptr;
        pObject->n20 = 0;
        pObject->b24 = false;
        pObject->tExtra.pData = nullptr;
        pObject->tExtra.nCount = 0;
        *(const void**)pObject = g_00000001417BD2D8;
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

struct Holder_1410E5DC0
{
    Object_1410E5DC0* pObject;

    ~Holder_1410E5DC0() { Reset(); }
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
    Object_1410E5DC0* Release()
    {
        Object_1410E5DC0* p = pObject;
        pObject = nullptr;
        return p;
    }
};

// 0x00000001410E5DC0
Object_1410E5DC0* sub_00000001410E5DC0(int nKind, const Span_1410E5DC0& tFirst, const Span_1410E5DC0& tSecond, const Span_1410E5DC0& tExtra)
{
    if (tFirst.nCount != tSecond.nCount || !tFirst.pData || !tFirst.nCount)
        return nullptr;
    Holder_1410E5DC0 tHolder{ New_1410E5DC0() };
    if (tHolder.pObject)
    {
        if (tExtra.pData && tExtra.nCount && !tHolder.pObject->SetExtra(tExtra))
            return nullptr;
        if (!sub_00000001410E6650(tHolder.pObject, nKind, tFirst, tSecond))
            return nullptr;
    }
    return tHolder.Release();
}
