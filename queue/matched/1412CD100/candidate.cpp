// iblis: std:c++17
// 0x00000001412CD100  basic_ios<char>::init(streambuf): ios_base::_Init (default flags, a new locale from the
// game's allocator), then the stream buffer, no tie, the widened fill character, and badbit without a buffer
#include <locale>

struct LocaleImp_1412CD100
{
    virtual void Slot0();
    virtual void _Incref();                 // 0x08
    virtual struct FacetBase_1412CD100* _Decref();   // 0x10
};
struct FacetBase_1412CD100
{
    virtual void Destroy(int nFlags);
};
struct Locale_1412CD100
{
    unsigned long long n00;                 // 0x00
    LocaleImp_1412CD100* _Ptr;              // 0x08
    explicit Locale_1412CD100(LocaleImp_1412CD100* p) : _Ptr(p) {}
    Locale_1412CD100(const Locale_1412CD100&);
    Locale_1412CD100(LocaleImp_1412CD100* p, Locale_1412CD100& tOut) : _Ptr(p) { tOut._Ptr = _Ptr; _Ptr->_Incref(); }
    Locale_1412CD100() {}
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Allocate_1412CD100 {};
// non-original stand-in for the game's allocating operator new (it returns null when the allocator fails).
inline void* operator new(unsigned long long nSize, Allocate_1412CD100) noexcept
{
    return GetAllocator()->Allocate(nSize, 0x10);
}

struct CType_140752B80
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
__declspec(noalias) const CType_140752B80& sub_0000000140752B80(Locale_1412CD100 tLocale);   // 0x0000000140752B80
// iblis: differs the others declare it as std const :: locale :: facet*(std const :: locale*), this function needs the members

struct Ios_1412CD100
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

    void clear(int nState);   // 0x00000001412CD220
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
        _Ploc = new (Allocate_1412CD100{}) std::locale;
    }
    char widen(char c) const
    {
        Locale_1412CD100 tKept;
        const char cWide = sub_0000000140752B80(Locale_1412CD100(((const Locale_1412CD100*)_Ploc)->_Ptr, tKept)).widen(c);
        if (tKept._Ptr)
        {
            if (FacetBase_1412CD100* pFacet = tKept._Ptr->_Decref())
                pFacet->Destroy(1);
        }
        return cWide;
    }
    void setstate(int nState) { clear(_Mystate | nState); }
};

// 0x00000001412CD100
void sub_00000001412CD100(Ios_1412CD100* pIos, void* pStreamBuf)
{
    pIos->_Init();
    pIos->_Mystrbuf = pStreamBuf;
    pIos->_Tiestr = nullptr;
    pIos->_Fillch = pIos->widen(' ');
    if (!pIos->_Mystrbuf)
        pIos->setstate(4);
}
