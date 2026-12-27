// The Debug build's source for this function (Iblis-2R-Debug 0x14102D440) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)0)

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return AtL(g_aDataTables, nArg1).pDataTables;
}
#undef _wassert
}
namespace dbg_1409994E0 {
static __forceinline long long sub_00000001409994E0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1409A1B90 {
static __forceinline long long sub_00000001409A1B90(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14095E250 {
struct D2DataTablesStrc;
struct Object_14095E250;
struct Object_14095E250
{
    char _unk0x00[0x1C0];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x15A0];
    unsigned char n15A0;                    // 0x15A0
    char _unk0x15A1[0x17];
    Object_14095E250* p15B8;                // 0x15B8
    Object_14095E250* p15C0;                // 0x15C0
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_00000001409994E0(void* a0) { return (void*)(unsigned long long)dbg_1409994E0::sub_00000001409994E0((char*)a0); }
static __forceinline void* sub_00000001409A1B90(void* a0) { return (void*)(unsigned long long)dbg_1409A1B90::sub_00000001409A1B90((char*)a0); }

static __forceinline bool sub_000000014095E250(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_00000001409A1B90(&pLocal1->n15A0))
        return false;
    Object_14095E250* pLocal2 = &((Object_14095E250*)sub_00000001409994E0(&pLocal1->n15A0))[nArg2];
    return pLocal2 >= pLocal1->p15B8 && pLocal2 < pLocal1->p15C0;
}

}
namespace dbg_14095E310 {
struct D2DataTablesStrc;
struct Object_14095E310;
struct Object_14095E310
{
    char _unk0x00[0x1C0];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x15A0];
    unsigned char n15A0;                    // 0x15A0
    char _unk0x15A1[0x1F];
    Object_14095E310* p15C0;                // 0x15C0
    Object_14095E310* p15C8;                // 0x15C8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_00000001409994E0(void* a0) { return (void*)(unsigned long long)dbg_1409994E0::sub_00000001409994E0((char*)a0); }
static __forceinline void* sub_00000001409A1B90(void* a0) { return (void*)(unsigned long long)dbg_1409A1B90::sub_00000001409A1B90((char*)a0); }

static __forceinline bool sub_000000014095E310(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_00000001409A1B90(&pLocal1->n15A0))
        return false;
    Object_14095E310* pLocal2 = &((Object_14095E310*)sub_00000001409994E0(&pLocal1->n15A0))[nArg2];
    return pLocal2 >= pLocal1->p15C0 && pLocal2 < pLocal1->p15C8;
}

}
namespace dbg_14095E3D0 {
struct D2DataTablesStrc;
struct Object_14095E3D0;
struct Object_14095E3D0
{
    char _unk0x00[0x1C0];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x15A0];
    unsigned char n15A0;                    // 0x15A0
    char _unk0x15A1[0x27];
    Object_14095E3D0* p15C8;                // 0x15C8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_00000001409994E0(void* a0) { return (void*)(unsigned long long)dbg_1409994E0::sub_00000001409994E0((char*)a0); }
static __forceinline void* sub_00000001409A1B90(void* a0) { return (void*)(unsigned long long)dbg_1409A1B90::sub_00000001409A1B90((char*)a0); }

static __forceinline bool sub_000000014095E3D0(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_00000001409A1B90(&pLocal1->n15A0))
        return false;
    Object_14095E3D0* pLocal2 = &((Object_14095E3D0*)sub_00000001409994E0(&pLocal1->n15A0))[nArg2];
    return pLocal2 >= pLocal1->p15C8;
}

}
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
extern char g_0000000141568C30[];   // 0x0000000141568C30
static __forceinline bool sub_000000014095E250(unsigned char a0, int a1) { return dbg_14095E250::sub_000000014095E250((unsigned char)a0, a1); }
static __forceinline bool sub_000000014095E310(unsigned char a0, int a1) { return dbg_14095E310::sub_000000014095E310((unsigned char)a0, a1); }
static __forceinline bool sub_000000014095E3D0(unsigned char a0, int a1) { return dbg_14095E3D0::sub_000000014095E3D0((unsigned char)a0, a1); }

// 0x00000001404AE100
void* sub_00000001404AE100(void* pArg1, int nArg2)
{
    if (sub_000000014095E250(3, nArg2))
        return (void*)"weapon";
    else if (sub_000000014095E310(3, nArg2))
        return (void*)"armor";
    else if (sub_000000014095E3D0(3, nArg2))
        return (void*)"misc";
    else
    {
        BC_ASSERT_ARGS(0, "false", "\"Unidentifiable item class %u\"", sub_0000000141030970, "Unidentifiable item class %u", nArg2);
        return g_0000000141568C30;
    }
}
