// 0x0000000140987760  appends {*pKey, *pValue} to an engine array of 16-byte entries, growing it by half when full
// (the grow is the verified 0x1400AD4E0's, inlined, for this element size).
template<class T, class I> __forceinline T& At1(T* p, I i) { return p[i]; }
template<class T, class I> __forceinline T& At2(I i, T* p) { return p[i]; }
template<class T, class I> __forceinline T& At3(T* const& p, const I& i) { return p[i]; }
template<class T, class I> __forceinline T& At4(T* p, I i) { return *(T*)((unsigned long long)p + i * sizeof(T)); }
template<class T, class I> __forceinline T& At5(T* p, I i) { return *(T*)(i * sizeof(T) + (unsigned long long)p); }
template<class T, class I> __forceinline T& At6(T* p, I i) { T* q = p; q += i; return *q; }
template<class T, class I> __forceinline T& At7(T* p, I i) { const unsigned long long n = i * sizeof(T); return *(T*)((char*)p + n); }
template<class T, class I> __forceinline T& At8(T* p, I i) { const long long n = (long long)i; T* const q = p; return *(n + q); }
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& At9(T* p, I i) { AtS<T> s = { p }; return s[i]; }
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
template<class T, class I> __forceinline T& AtB(T* p, I i) { long long n = (long long)i; long long& r = n; return p[r]; }
template<class T, class I> __forceinline T& AtC(T* p, I i) { T* q = p; T*& r = q; return r[i]; }
template<class T, class I> __forceinline T& AtD(T* p, I i) { const T* q = p + i; return *(T*)q; }
template<class T, class I> __forceinline T& AtE(T* p, I i) { return *(T*)((char*)p - (-(long long)i * (long long)sizeof(T))); }
template<class T, class I> __forceinline T& AtF(T* p, I i) { union { T* q; unsigned long long n; } u; u.q = p; u.n += i * sizeof(T); return *u.q; }
template<class T, class I> __forceinline T& AtG(T* const& p, const I& i) { T* q = p; I n = i; return q[n]; }
template<class T, class I> __forceinline T& AtH(T* const& p, const I& i) { I n = i; T* q = p; return q[n]; }
template<class T, class I> struct AtP { T* b; I n; };
template<class T, class I> struct AtQ { I n; T* b; };
template<class T, class I> __forceinline T& AtI(T* p, I i) { AtP<T, I> s; s.b = p; s.n = i; const AtP<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtJ(T* p, I i) { AtQ<T, I> s; s.n = i; s.b = p; const AtQ<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
template<class T, class I> __forceinline T& AtL(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return *r.b; }
template<class T, class I> __forceinline T& AtM(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; const long long n = (long long)i; const long long& k = n; return r.b[k]; }
template<class T, class I> __forceinline T& AtN(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }
template<class T, class I> __forceinline T& AtO(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>* r = &s; return *(T*)((unsigned long long)i * sizeof(T) + (unsigned long long)r->b); }
template<class T, class I> __forceinline T& AtR(T* p, I i) { AtS<T> s; s.b = p; T*& r = s.b; return r[i]; }
struct IAllocator_415AEB00;
struct AllocatorVtbl_1400AD4E0
{
    void* slots[1];
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots10[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1400AD4E0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Element_140987760
{
    unsigned int nKey; // 0x00
    void* pValue;      // 0x08

    Element_140987760& operator=(const Element_140987760& tOther)
    {
        nKey = tOther.nKey;
        pValue = tOther.pValue;
        return *this;
    }
};

struct Array_140987760
{
    Element_140987760* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
            if (nNewCapacity < nRequired)
                nNewCapacity = nRequired;
            nCapacity = nNewCapacity;
            IAllocator_415AEB00* pAlloc = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAlloc->pVtbl->Allocate;
            Element_140987760* pNew = (Element_140987760*)pfnAlloc(pAlloc, nNewCapacity * 16, 16);
            Element_140987760* pDest = pNew;
            for (Element_140987760 *pSrc = pData, *pEnd = pData + nCount; pSrc != pEnd; ++pSrc, ++pDest)
                *pDest = *pSrc;
            if (!bNotOwned)
            {
                Element_140987760* pOld = pData;
                IAllocator_415AEB00* pFreeAlloc = sub_0000000140BB4BD0();
                pFreeAlloc->pVtbl->Free(pFreeAlloc, pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void sub_0000000140987760(const unsigned int* pKey, void* const* pValue);
};

// 0x0000000140987760
void Array_140987760::sub_0000000140987760(const unsigned int* pKey, void* const* pValue)
{
    if (nCount == nCapacity)
        Reserve(nCapacity + 1);
    Element_140987760* pEntry = &AtL(pData, nCount);
    pEntry->nKey = *pKey;
    pEntry->pValue = *pValue;
    ++nCount;
}
