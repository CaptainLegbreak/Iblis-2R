template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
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
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Copy assignment of a vector of 0x78-byte records: assigns over what is there and constructs or destroys the rest, or
// starts again with new storage when the old is too small.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1404D5150;
typedef void* (*AllocFn_1404D5150)(Allocator_1404D5150* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1404D5150
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1404D5150 pfnAlloc;             // 0x08
};
struct Allocator_1404D5150
{
    AllocatorVtbl_1404D5150* pVtbl;         // 0x00
};

struct String_1404D5150
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10: negative when the text is in the buffer
    char aBuffer[0x40];                     // 0x18

    __forceinline ~String_1404D5150()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pText;
            sub_0000000140BB4BD0()->Free(pMemory); _ReadWriteBarrier();
        }
    }
};
struct Record_1404D5300
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1404D5150 tName;                 // 0x08
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    unsigned long long n70;                 // 0x70
};
struct Element_1404D53A0;
Record_1404D5300* sub_00000001404D5300(Record_1404D5300* pFirst, Record_1404D5300* pLast, Record_1404D5300* pDest);   // 0x00000001404D5300
Element_1404D53A0* sub_00000001404D53A0(const Element_1404D53A0* pFirst, const Element_1404D53A0* pLast, Element_1404D53A0* pDest);   // 0x00000001404D53A0

static __forceinline void Destroy(Record_1404D5300* pFirst, Record_1404D5300* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_1404D5300();
}
static __forceinline Record_1404D5300* CopyNew(const Record_1404D5300* pFirst, const Record_1404D5300* pLast, Record_1404D5300* pDest)
{
    return (Record_1404D5300*)sub_00000001404D53A0((const Element_1404D53A0*)pFirst, (const Element_1404D53A0*)pLast, (Element_1404D53A0*)pDest);
}

struct Vector_1404D5150
{
    Record_1404D5300* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_1404D5150& operator=(const Vector_1404D5150& tOther);
};

// 0x00000001404D5150
Vector_1404D5150& Vector_1404D5150::operator=(const Vector_1404D5150& tOther)
{
    if (Hold5(this != &tOther))
    {
        if (tOther.nSize <= nSize)
        {
            Record_1404D5300* pEnd = sub_00000001404D5300(tOther.pData, tOther.pData + tOther.nSize, pData);
            Destroy(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Record_1404D5300* pEnd = sub_00000001404D5300(tOther.pData, tOther.pData + nSize, pData);
            CopyNew(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
            }
            const unsigned long long nNew = tOther.nSize;
            Allocator_1404D5150* pAllocator = (Allocator_1404D5150*)sub_0000000140BB4BD0();
            AllocFn_1404D5150 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
            Record_1404D5300* pNew = (Record_1404D5300*)pfnAlloc(pAllocator, nNew * sizeof(Record_1404D5300), 8);
            CopyNew(tOther.pData, (&AtF(tOther.pData, tOther.nSize)), pNew);
            nSize = tOther.nSize;
            const unsigned long long nCap = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *(&nSize + 1) = nCap;
        }
    }
    return *this;
}
