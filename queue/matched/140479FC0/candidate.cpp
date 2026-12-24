#include <cstring>
#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pSlot2;
    void* pSlot3;
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

__forceinline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with a buffer of its own for up to 15 characters; the top bit of its capacity marks storage it does not own.
struct String_140B4B100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140B4B100(const char* szText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, nLength);
    }
    __forceinline explicit String_140B4B100(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, *szText ? strlen(szText) : 0);
    }
    __forceinline String_140B4B100(const String_140B4B100& tOther)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), tOther.pData, tOther.nSize);
    }
    String_140B4B100(String_140B4B100&& tOther);   // 0x000000014005D040
    __forceinline ~String_140B4B100()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            Release(pMemory);
        }
    }
};
String_140B4B100 sub_0000000140B4B100(unsigned long long nValue);   // 0x0000000140B4B100

// A name and its value for a presence update.
struct Attribute_140479FC0
{
    String_140B4B100 tName;                 // 0x00
    String_140B4B100 tValue;                // 0x28

    template <unsigned long long N>
    __forceinline Attribute_140479FC0(const char (&szName)[N], String_140B4B100&& tText)
        : tName(szName, N - 1), tValue(static_cast<String_140B4B100&&>(tText))
    {
    }
    template <unsigned long long N>
    __forceinline Attribute_140479FC0(const char (&szName)[N], const char* szText)
        : tName(szName, N - 1), tValue(szText)
    {
    }
    Attribute_140479FC0(Attribute_140479FC0&& tOther) : tName(static_cast<String_140B4B100&&>(tOther.tName)), tValue(static_cast<String_140B4B100&&>(tOther.tValue)) {}
    __forceinline Attribute_140479FC0(const Attribute_140479FC0& tOther) : tName(tOther.tName), tValue(tOther.tValue) {}
};

struct Array_140479FC0;
static void sub_000000014047E320(Array_140479FC0* pArray, unsigned long long nMinimum);

inline void DestroyAttributes(Attribute_140479FC0* pFirst, Attribute_140479FC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Attribute_140479FC0();
}

template <class T>
struct Backout_140479FC0
{
    T* pFirst;
    T* pLast;

    __forceinline explicit Backout_140479FC0(T* p) : pFirst(p), pLast(p) {}
    __forceinline void Add(const T& tFrom)
    {
        new (pLast) T(tFrom);
        ++pLast;
    }
};

struct Array_140479FC0
{
    Attribute_140479FC0* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Attribute_140479FC0* begin() const { return pData; }
    Attribute_140479FC0* end() const { return pData + nSize; }

    __forceinline Array_140479FC0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline Array_140479FC0(const Array_140479FC0& tOther)
    {
        Assign(tOther.begin(), tOther.end());
    }
    __forceinline void Assign(const Attribute_140479FC0* pBegin, const Attribute_140479FC0* pEnd)
    {
        const unsigned long long nCount = pEnd - pBegin;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pData = static_cast<Attribute_140479FC0*>(pfnAlloc(pAllocator, nCount * sizeof(Attribute_140479FC0), 16));
        nCapacity = nCount;
        bNotOwned = 0;
        Backout_140479FC0<Attribute_140479FC0> tDone(pData);
        for (; pBegin != pEnd; ++pBegin)
            tDone.Add(*pBegin);
        nSize = nCount;
    }
    __forceinline ~Array_140479FC0()
    {
        for (Attribute_140479FC0 *p = begin(), *pLast = end(); p != pLast; ++p)
            p->~Attribute_140479FC0();
        if (!bNotOwned)
            Release(pData);
    }
    template <unsigned long long N, class T>
    __forceinline void Add(const char (&szName)[N], T&& tValue)
    {
        if (nSize == nCapacity)
            sub_000000014047E320(this, nCapacity + 1);
        new (pData + nSize) Attribute_140479FC0(szName, static_cast<T&&>(tValue));
        ++nSize;
    }
};

// Makes room for at least the given number of attributes. Defined here because the link knew what it leaves alone.
// 0x000000014047E320
static __declspec(noinline) void sub_000000014047E320(Array_140479FC0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNew < nMinimum)
            nNew = nMinimum;
        pArray->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Attribute_140479FC0* pNew = static_cast<Attribute_140479FC0*>(pfnAlloc(pAllocator, nNew * sizeof(Attribute_140479FC0), 16));
        Attribute_140479FC0* pFirst = pArray->pData;
        Attribute_140479FC0* pLast = pFirst + pArray->nSize;
        Attribute_140479FC0* pDest = pNew;
        for (; pFirst != pLast; ++pDest, ++pFirst)
            new (pDest) Attribute_140479FC0(static_cast<Attribute_140479FC0&&>(*pFirst));
        DestroyAttributes(pArray->pData, pArray->pData + pArray->nSize);
        if (!pArray->bNotOwned)
            Release(pArray->pData);
        pArray->pData = pNew;
        pArray->bNotOwned = 0;
    }
}

struct Worker_140089D50;
Worker_140089D50* sub_0000000140089D50();   // 0x0000000140089D50


// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14005E9D0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14005E9D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            Release(pMemory);
        }
    }
};


// A 0x50-byte element.
struct Element_14005E9D0
{
    Buffer_14005E9D0 tFirst;   // 0x0
    char aPad18[0x10];
    Buffer_14005E9D0 tSecond;   // 0x28
    char aPad40[0x10];
};

// The array's storage, count and capacity.
struct Array_14005E9D0
{
    Element_14005E9D0* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};
// 0x000000014005E9D0
static __declspec(noinline) void sub_000000014005E9D0(Array_14005E9D0* pArray)
{
    for (Element_14005E9D0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_14005E9D0();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        Release(pData);
        pArray->pData = nullptr;
    }
}

// The helper takes the array by value and destroys that copy, so it gets the copy's address.
typedef void (*DestroyCopy)(Array_140479FC0 tArray);
static __forceinline void DestroyCopy_140479FC0(const Array_140479FC0& tArray)
{
    reinterpret_cast<DestroyCopy>(&sub_000000014005E9D0)(tArray);
}

// Tells the service which character plays and whether it is online.
// 0x0000000140479FC0
void sub_0000000140479FC0(unsigned long long nCharacterId, bool bOnline)
{
    Array_140479FC0 tAttributes;
    tAttributes.Add("character_id", sub_0000000140B4B100(nCharacterId));
    tAttributes.Add("is_online", bOnline ? "true" : "false");
    sub_0000000140089D50();
    DestroyCopy_140479FC0(tAttributes);
}
