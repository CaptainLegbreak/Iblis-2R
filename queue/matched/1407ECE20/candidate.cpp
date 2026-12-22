// Trims the child array to its size, then prepares each child with the context and remembers where the
// children of kinds 0x19 and 0x1A sit.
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
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Array_1407E61B0
{
    void* pData;            // 0x00
    unsigned int nSize;     // 0x08
    unsigned int nCapacity; // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount); // 0x00000001407E61B0
struct Kind_1407ECE20
{
    char unk0x00[0x50];
    int nKind; // 0x50
};
struct Child_1407ECE20
{
    char unk0x00[0x18];
    Kind_1407ECE20* pKind; // 0x18
};
void sub_00000001407ECEF0(Child_1407ECE20* pChild, void* pContext); // 0x00000001407ECEF0
struct Owner_1407ECE20
{
    char unk0x00[0x10];
    unsigned int nIndex19; // 0x10
    unsigned int nIndex1A; // 0x14
    char unk0x18[0x08];
    Array_1407E61B0 tChildren; // 0x20
};
// 0x00000001407ECE20
void sub_00000001407ECE20(Owner_1407ECE20* pOwner, void* pContext)
{
    Array_1407E61B0* pChildren = &pOwner->tChildren;
    unsigned int nSize = pChildren->nSize;
    if (!nSize)
    {
        if (pChildren->pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pChildren->pData, 0);
            else
                sub_00000001407E3030(pChildren->pData, 0);
            pChildren->pData = nullptr;
        }
    }
    else if (nSize == pChildren->nCapacity || sub_00000001407E61B0(pChildren, nSize))
    {
        pChildren->nSize = nSize;
    }
    for (unsigned int i = 0; i < pChildren->nSize; ++i)
    {
        Child_1407ECE20** ppChildren = static_cast<Child_1407ECE20**>(pChildren->pData);
        sub_00000001407ECEF0(AtA(ppChildren, i), pContext);
        int nKind = AtA(static_cast<Child_1407ECE20**>(pChildren->pData), i)->pKind->nKind;
        if (nKind == 0x19)
            pOwner->nIndex19 = i;
        else if (nKind == 0x1A)
            pOwner->nIndex1A = i;
    }
}
