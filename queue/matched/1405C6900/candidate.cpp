// Copy-constructs a chained hash map in place: copies the header and the table settings, allocates the buckets,
// then copies every node of every source bucket to the front of the same bucket.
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
struct BlzIntHashTable
{
    unsigned long long nBucketCount;
    void** ppBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long); // 0x140097090

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x140BB4BD0
struct VTable_00000001405C6900
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Pair_00000001405C6900
{
    float fA;
    float fB;
};

struct Node_00000001405C6900
{
    Node_00000001405C6900* pNext; // 0x00
    Pair_00000001405C6900 tKey;   // 0x08
    int nValue;                   // 0x10
};

struct Table_00000001405C6900
{
    unsigned long long nBucketCount;   // 0x00
    Node_00000001405C6900** ppBuckets; // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18
};

struct Map_00000001405C6900
{
    void* pHeader;                 // 0x00
    Table_00000001405C6900 tTable; // 0x08
};

// 0x00000001405C6900
void sub_00000001405C6900(void* pAllocator, Map_00000001405C6900* pDest, const Map_00000001405C6900* pSource)
{
    pDest->pHeader = pSource->pHeader;
    Table_00000001405C6900* pTable = &pDest->tTable;
    pTable->nBucketCount = pSource->tTable.nBucketCount;
    pTable->nSize = pSource->tTable.nSize;
    pTable->ppBuckets = 0;
    pTable->fMaxLoadFactor = pSource->tTable.fMaxLoadFactor;
    sub_0000000140097090_Rehash(reinterpret_cast<BlzIntHashTable*>(pTable), pTable->nBucketCount);
    if (!pSource->tTable.ppBuckets)
        return;
    for (unsigned long long i = 0; i < pTable->nBucketCount; ++i)
    {
        struct W_ppBuckets_1
        {
            Node_00000001405C6900** v;
        };
        W_ppBuckets_1 w_ppBuckets;
        w_ppBuckets.v = pTable->ppBuckets;
        for (const Node_00000001405C6900* pNode = AtL(pSource->tTable.ppBuckets, i); pNode; pNode = pNode->pNext)
        {
            IAllocator_415AEB00* pAlloc = sub_0000000140BB4BD0();
            auto pfnAllocate = (*reinterpret_cast<VTable_00000001405C6900**>(pAlloc))->Allocate;
            Node_00000001405C6900* pCopy = static_cast<Node_00000001405C6900*>(pfnAllocate(pAlloc, sizeof(Node_00000001405C6900), 16));
            pCopy->pNext = AtL(w_ppBuckets.v, i);
            pCopy->tKey = pNode->tKey;
            pCopy->nValue = pNode->nValue;
            AtL(w_ppBuckets.v, i) = pCopy;
        }
    }
}
