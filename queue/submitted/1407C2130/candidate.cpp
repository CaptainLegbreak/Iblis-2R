// The STL's std::_Locinfo constructor, built from the C++ runtime's own declarations.
[[noreturn]] void sub_0000000141547410(const char* szMessage);   // 0x0000000141547410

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
        _Yarn() noexcept : _Myptr(nullptr), _Nul(0) {}
        ~_Yarn() noexcept;

    private:
        _Elem* _Myptr;
        _Elem _Nul;
    };

    class _Locinfo
    {
    public:
        explicit _Locinfo(const char* _Pch);
        static void __cdecl _Locinfo_ctor(_Locinfo* _Pthis, const char* _Pch);

    private:
        _Lockit _Lock;                       // 0x00
        _Yarn<char> _Days;                   // 0x08
        _Yarn<char> _Months;                 // 0x18
        _Yarn<wchar_t> _W_Days;              // 0x28
        _Yarn<wchar_t> _W_Months;            // 0x38
        _Yarn<char> _Oldlocname;             // 0x48
        _Yarn<char> _Newlocname;             // 0x58
    };

    // Locks the locale table, clears the cached names, then loads the named locale; a null name throws.
    // 0x00000001407C2130
    _Locinfo::_Locinfo(const char* _Pch) : _Lock(0)
    {
        if (_Pch)
            _Locinfo_ctor(this, _Pch);
        else
            sub_0000000141547410("bad locale name");
    }
}
