inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate_140EFBF40(void* pMemory, unsigned long long nSize)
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

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140EFBF40
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_140EFBF40
{
    Object_140EFBF40* p;

    Ref_140EFBF40(const Ref_140EFBF40& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~Ref_140EFBF40() { Object_140EFBF40* pObject = p; if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1) pObject->Release(); }
};

inline void DestructItems_140EFBF40(Ref_140EFBF40* pItems, int nCount)
{
    Ref_140EFBF40* pEnd = pItems + (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        pEnd[i].~Ref_140EFBF40();
}

// A growable array of counted pointers.
struct Array_140EFBF40
{
    typedef Ref_140EFBF40 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    void sub_0000000140EFBF40(const Array_140EFBF40& tOther);
};

// Copy-assigns: drops every element, grows to the other array's size if needed and copies its elements in.
// 0x0000000140EFBF40
void Array_140EFBF40::sub_0000000140EFBF40(const Array_140EFBF40& tOther)
{
    if (tOther.pData == pData)
        return;
    DestructItems_140EFBF40(pData, nSize);
    nSize = 0;
    if (!tOther.pData)
        return;
    unsigned int nCount = tOther.nSize;
    if (!nCount)
        return;
    if (nCount > nCapacity)
    {
        void* pNew = Reallocate_140EFBF40(pData, (unsigned long long)nCount * sizeof(Element));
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
