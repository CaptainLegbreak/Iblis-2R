// iblis: std:c++17
// 0x0000000141358450  basic_ios<char>::init(streambuf): ios_base::_Init (default flags, a new locale from the
// game's allocator), then the stream buffer, no tie, the widened fill character, and badbit without a buffer
#include <locale>

struct LocaleImp_141358450
{
    virtual void Slot0();
    virtual void _Incref();                 // 0x08
    virtual struct FacetBase_141358450* _Decref();   // 0x10
};
struct FacetBase_141358450
{
    virtual void Destroy(int nFlags);
};
struct Locale_141358450
{
    unsigned long long n00;                 // 0x00
    LocaleImp_141358450* _Ptr;              // 0x08
    explicit Locale_141358450(LocaleImp_141358450* p) : _Ptr(p) {}
    Locale_141358450(const Locale_141358450&);
    Locale_141358450(LocaleImp_141358450* p, Locale_141358450& tOut) : _Ptr(p) { tOut._Ptr = _Ptr; _Ptr->_Incref(); }
    Locale_141358450() {}
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Allocate_141358450 {};
// non-original stand-in for the game's allocating operator new (it returns null when the allocator fails).
inline void* operator new(unsigned long long nSize, Allocate_141358450) noexcept
{
    return GetAllocator()->Allocate(nSize, 0x10);
}

struct CType_1407C3750
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual char do_widen(char c) const;   // 0x40
    char widen(char c) const { return do_widen(c); }
};
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) const CType_1407C3750& sub_00000001407C3750(Locale_141358450 tLocale);   // 0x00000001407C3750
// iblis: differs the others declare it as std const :: locale :: facet*(std const :: locale*), this function needs the members

struct Ios_141358450
{
    const void* pVtbl;                  // 0x00
    unsigned long long _Stdstr;         // 0x08
    int _Mystate;                       // 0x10
    int _Except;                        // 0x14
    int _Fmtfl;                         // 0x18
    long long _Prec;                    // 0x20
    long long _Wide;                    // 0x28
    void* _Arr;                         // 0x30
    void* _Calls;                       // 0x38
    std::locale* _Ploc;                 // 0x40
    void* _Mystrbuf;                    // 0x48
    void* _Tiestr;                      // 0x50
    char _Fillch;                       // 0x58

    void clear(int nState);   // 0x0000000141358570
    void _Init()
    {
        _Ploc = nullptr;
        _Stdstr = 0;
        _Except = 0;
        _Fmtfl = 0x201;
        _Prec = 6;
        _Wide = 0;
        _Arr = nullptr;
        _Calls = nullptr;
        _Mystate = 0;
        _Ploc = new (Allocate_141358450{}) std::locale;
    }
    char widen(char c) const
    {
        Locale_141358450 tKept;
        const char cWide = sub_00000001407C3750(Locale_141358450(((const Locale_141358450*)_Ploc)->_Ptr, tKept)).widen(c);
        if (tKept._Ptr)
        {
            if (FacetBase_141358450* pFacet = tKept._Ptr->_Decref())
                pFacet->Destroy(1);
        }
        return cWide;
    }
    void setstate(int nState) { clear(_Mystate | nState); }
};

// 0x0000000141358450
void sub_0000000141358450(Ios_141358450* pIos, void* pStreamBuf)
{
    pIos->_Init();
    pIos->_Mystrbuf = pStreamBuf;
    pIos->_Tiestr = nullptr;
    pIos->_Fillch = pIos->widen(' ');
    if (!pIos->_Mystrbuf)
        pIos->setstate(4);
}
