// iblis: eh:sc
// The STL's ctype<unsigned short>::_Getcat: makes the facet for a locale when the caller has none yet, filling its
// character-class table and its conversion data from a _Locinfo for the locale's name.
void* sub_0000000140B56FD0(unsigned long long nSize);   // 0x0000000140B56FD0
void sub_00000001405462D0(void* pMemory, unsigned long long nSize);   // 0x00000001405462D0
extern const char g_0000000141559468[];   // 0x00000001415594E8
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct _Ctypevec
{
    unsigned long _Page;
    const short* _Table;
    int _Delfl;
    wchar_t* _LocaleName;
};

struct _Cvtvec
{
    unsigned int _Page;
    unsigned int _Mbcurmax;
    int _Isclocale;
    unsigned char _Isleadbyte[32];
};

extern "C" _Ctypevec __cdecl _Getctype();
extern "C" _Cvtvec __cdecl _Getcvt();

namespace std
{
    class _Lockit
    {
    public:
        explicit _Lockit(int nKind) noexcept;
        ~_Lockit() noexcept;

    private:
        int _Locktype;
    };

    template <class _Elem>
    class _Yarn
    {
    public:
        const _Elem* c_str() const noexcept { return _Myptr ? _Myptr : &_Nul; }

    private:
        _Elem* _Myptr;
        _Elem _Nul;
    };

    class _Locinfo
    {
    public:
        explicit _Locinfo(const char* _Pch);
        ~_Locinfo() noexcept;

        _Ctypevec _Getctype() const { return ::_Getctype(); }
        _Cvtvec _Getcvt() const { return ::_Getcvt(); }

    private:
        _Lockit _Lock;                       // 0x00
        _Yarn<char> _Days;                   // 0x08
        _Yarn<char> _Months;                 // 0x18
        _Yarn<wchar_t> _W_Days;              // 0x28
        _Yarn<wchar_t> _W_Months;            // 0x38
        _Yarn<char> _Oldlocname;             // 0x48
        _Yarn<char> _Newlocname;             // 0x58
    };
}

struct LocaleImp_1414C3CCC
{
    char unk0x00[0x28];
    std::_Yarn<char> _Name;                 // 0x28
};

struct Locale_1414C3CCC
{
    char unk0x00[0x8];
    LocaleImp_1414C3CCC* _Ptr;              // 0x08

    const char* c_str() const { return _Ptr ? _Ptr->_Name.c_str() : g_0000000141568C30; }
};

struct CtypeU_1414C3CCC
{
    const void* pVtbl;                      // 0x00
    unsigned int _Myrefs;                   // 0x08
    _Ctypevec _Ctype;                       // 0x10
    _Cvtvec _Cvt;                           // 0x30

    explicit CtypeU_1414C3CCC(const std::_Locinfo& _Lobj, unsigned long long _Refs = 0)
    {
        _Myrefs = static_cast<unsigned int>(_Refs);
        pVtbl = g_0000000141559468;
        _Ctype = _Lobj._Getctype();
        _Cvt = _Lobj._Getcvt();
    }

    static void* operator new(unsigned long long nSize) { return sub_0000000140B56FD0(nSize); }
    static void operator delete(void* pMemory, unsigned long long nSize) { sub_00000001405462D0(pMemory, nSize); }
};

// 0x00000001414C3CCC
unsigned long long sub_00000001414C3CCC(const CtypeU_1414C3CCC** _Ppf, const Locale_1414C3CCC* _Ploc)
{
    if (_Ppf && !*_Ppf)
        *_Ppf = new CtypeU_1414C3CCC(std::_Locinfo(_Ploc->c_str()));
    return 2;
}
