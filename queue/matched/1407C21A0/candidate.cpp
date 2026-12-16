// The STL's std::_Locinfo destructor, built from the C++ runtime's own declarations.
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs free() takes the pointer it releases (rcx = _Myptr); the void() declarations are unedited starter stubs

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
        ~_Yarn() noexcept { _Tidy(); }

    private:
        void _Tidy() noexcept
        {
            if (_Myptr)
                sub_000000014157AA04(_Myptr);
            _Myptr = nullptr;
        }

        _Elem* _Myptr;
        _Elem _Nul;
    };

    class _Locinfo
    {
    public:
        ~_Locinfo() noexcept;
        static void __cdecl _Locinfo_dtor(_Locinfo* _Pthis);

    private:
        _Lockit _Lock;                       // 0x00
        _Yarn<char> _Days;                   // 0x08
        _Yarn<char> _Months;                 // 0x18
        _Yarn<wchar_t> _W_Days;              // 0x28
        _Yarn<wchar_t> _W_Months;            // 0x38
        _Yarn<char> _Oldlocname;             // 0x48
        _Yarn<char> _Newlocname;             // 0x58
    };

    // Restores the previous locale, frees the six cached name strings (last first), then unlocks.
    // 0x00000001407C21A0
    _Locinfo::~_Locinfo() noexcept
    {
        _Locinfo_dtor(this);
    }
}
