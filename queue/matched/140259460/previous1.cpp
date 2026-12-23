#include <new>
// Non-original explicit unrolling of the actual eight stat pairs preserves the first load temporary.
#include <cstring>
// Non-original cached eight-stat-pair node follows80-byte pool stride, ID/head and record array offsets.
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
struct Record1402A06A0;
struct Node_140259460
{
    int id, a[8], b[8], unused;
    Node_140259460* next;
    Node_140259460(int, const Record1402A06A0&);
};
struct Owner
{
    char p[0x118];
    Node_140259460* first;
};
struct Record1402A06A0
{
    char p[0x48];
    int a[8], b[8];
    char tail[0x14];
};
Record1402A06A0* sub_00000001402A06A0(unsigned char, int); // 0x00000001402A06A0
struct sub_0000000140BC7BB0_Object;
struct Pool_15B2CC0;
extern Pool_15B2CC0 g_0000000141E14E60;   // 0x0000000141E14E60
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern _RTL_SRWLOCK g_0000000141E14EF8; // 0x0000000141E14EF8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
// Non-original constructor boundary models the actual zero-plus-eight-pair initialization.
inline Node_140259460::Node_140259460(int key, const Record1402A06A0& record)
{
    memset(this, 0, sizeof(*this));
    id = key;
    for (int i = 0; i < 8; ++i)
    {
        a[i] = record.a[i];
        AtA(b, i) = record.b[i];
    }
}
// 0x0000000140259460
Node_140259460* sub_0000000140259460(unsigned char version, Owner* owner, int id)
{
    for (auto p = owner->first; p; p = p->next)
        if (p->id == id)
            return p;
    auto record = sub_00000001402A06A0(version, id);
    AcquireSRWLockExclusive(&g_0000000141E14EF8);
    auto node = (Node_140259460*)sub_0000000140BC8000(&(*(sub_0000000140BC7BB0_Object*)&g_0000000141E14E60));
    ReleaseSRWLockExclusive(&g_0000000141E14EF8);
    new (node) Node_140259460(id, *record);
    node->next = owner->first;
    owner->first = node;
    return node;
}
