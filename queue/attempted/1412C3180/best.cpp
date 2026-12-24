// Frees every node of a hash map of queues (draining each one), then its bucket array.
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
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Queue_1412BFEC0;
void sub_00000001412BFEC0(Queue_1412BFEC0* pThis);   // 0x00000001412BFEC0
struct QueueNode_1412C3050;
void sub_00000001412C3750(Queue_1412BFEC0* pQueue, QueueNode_1412C3050* pTop);   // 0x00000001412C3750

struct Pool140B90240;
void sub_0000000140B90240(Pool140B90240* pThis);   // 0x0000000140B90240

struct alignas(16) Head_1412C3050
{
    QueueNode_1412C3050* pTop;              // 0x00
    long long nTag;                         // 0x08
};

struct Node_1412C3050
{
    Node_1412C3050* pNext;                  // 0x00
    char pad08[8];
    unsigned long long nKey;                // 0x10
    char pad18[8];
    char aQueue[0x10];                      // 0x20
    Head_1412C3050 tHead;                   // 0x30
    char aPool[0x10];                       // 0x40

    void Destroy()
    {
        sub_00000001412BFEC0((Queue_1412BFEC0*)aQueue);
        struct { QueueNode_1412C3050* pTop; long long nTag; } tCurrent = {};
        _InterlockedCompareExchange128((long long volatile*)&tHead, 0, 0, (long long*)&tCurrent);
        sub_00000001412C3750((Queue_1412BFEC0*)aQueue, tCurrent.pTop);
        sub_0000000140B90240((Pool140B90240*)aPool);
    }
};

struct Map_1412C3180
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412C3050** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

// 0x00000001412C3180
void sub_00000001412C3180(Map_1412C3180* pMap)
{
    if (!pMap->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
    {
        for (Node_1412C3050* pNode = AtR(pMap->ppBuckets, i); pNode;)
        {
            Node_1412C3050* const pNext = pNode->pNext;
            pNode->Destroy();
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
    void* p = pMap->ppBuckets;
    sub_0000000140B3AC60()->Free(p);
    pMap->ppBuckets = nullptr;
}
