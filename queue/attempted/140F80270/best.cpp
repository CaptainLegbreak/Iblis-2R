inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate_140F80270(void* pMemory, unsigned long long nSize)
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

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140F80270
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_140F80270
{
    Object_140F80270* p;

    Ref_140F80270(const Ref_140F80270& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~Ref_140F80270() { Object_140F80270* pObject = p; if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1) pObject->Release(); }
};

inline void DestructItems_140F80270(Ref_140F80270* pItems, int nCount)
{
    Ref_140F80270* pEnd = pItems + (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        pEnd[i].~Ref_140F80270();
}

// A growable array of counted pointers.
struct Array_140F80270
{
    typedef Ref_140F80270 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    void sub_0000000140F80270(const Array_140F80270& tOther);
};

// Copy-assigns: drops every element, grows to the other array's size if needed and copies its elements in.
// 0x0000000140F80270
void Array_140F80270::sub_0000000140F80270(const Array_140F80270& tOther)
{
    if (tOther.pData == pData)
        return;
    DestructItems_140F80270(pData, nSize);
    nSize = 0;
    if (!tOther.pData)
        return;
    unsigned int nCount = tOther.nSize;
    if (!nCount)
        return;
    if (nCount > nCapacity)
    {
        void* pNew = Reallocate_140F80270(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return;
        pData = (Element*)pNew;
        nCapacity = nCount;
    }
    nSize = nCount;
    Element* pBase = pData;
    for (unsigned int i = 0; i < nCount; ++i)
        new (&pBase[i]) Element(tOther.pData[i]);
}
