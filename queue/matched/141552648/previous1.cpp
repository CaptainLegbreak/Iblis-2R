// iblis: opt:s
// iblis: eh:sc
// The STL's ctype<wchar_t>::_Getcat: makes the facet for a locale when the caller has none yet, filling its
// character-class table and its conversion data from a _Locinfo for the locale's name.
void* sub_0000000140BD1BC0(unsigned long long nSize);   // 0x0000000140BD1BC0
void operator delete(void* pMemory, unsigned long long nSize);   // 0x00000001405B4DA0
// iblis: differs the sized delete the new-expression cleanup calls with the facet size; the image has one runtime delete at this address
extern const char g_00000001415E7720[];   // 0x00000001415E7720
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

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
        explicit _Locinfo(const char* _Pch);   // 0x00000001407C2130
        ~_Locinfo() noexcept;   // 0x00000001407C21A0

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

struct LocaleImp_141552648
{
    char unk0x00[0x28];
    std::_Yarn<char> _Name;                 // 0x28
};

struct Locale_141552648
{
    char unk0x00[0x8];
    LocaleImp_141552648* _Ptr;              // 0x08

    const char* c_str() const { return _Ptr ? _Ptr->_Name.c_str() : g_00000001415F6C40; }
};

struct Facet_141552648
{
    const void* pVtbl;                      // 0x00
    unsigned int _Myrefs;                   // 0x08

    explicit Facet_141552648(const std::_Locinfo& _Lobj, unsigned long long _Refs = 0)
    {
        _Myrefs = static_cast<unsigned int>(_Refs);
        pVtbl = g_00000001415E7720;
    }

    static void* operator new(unsigned long long nSize) { return sub_0000000140BD1BC0(nSize); }
};

// The STL facet's _Getcat: makes the facet (no locale data kept) when the caller has none yet.
// 0x0000000141552648
unsigned long long sub_0000000141552648(const Facet_141552648** _Ppf, const Locale_141552648* _Ploc)
{
    if (_Ppf && !*_Ppf)
        *_Ppf = new Facet_141552648(std::_Locinfo(_Ploc->c_str()));
    return 3;
}
