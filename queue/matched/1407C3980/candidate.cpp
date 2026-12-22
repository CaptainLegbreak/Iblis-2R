// std::use_facet<_Facet>(const locale&) from the MSVC STL (no /EH: a failed _Getcat aborts), built from the C++
// runtime's own declarations as in 0x1407C21A0. The facet's id is 0x142067EC0, its cached _Psave 0x141F6FE68 and its
// _Getcat 0x1407C3D60.
extern "C" __declspec(noreturn) void __cdecl abort();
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
    class locale
    {
    public:
        class facet
        {
        public:
            virtual void _Slot0();
            virtual void _Incref() noexcept;
        };
        class id
        {
        public:
            __forceinline operator unsigned long long() noexcept
            {
                if (_Id == 0)
                {
                    _Lockit _Lock(0);
                    if (_Id == 0)
                    {
                        ++_Id_cnt;
                        _Id = _Id_cnt;
                    }
                }
                return _Id;
            }
            unsigned long long _Id;
            static int _Id_cnt;   // 0x0000000141D655B0
        };
        struct _Locimp
        {
            char _Pad00[0x10];
            facet** _Facetvec;                  // 0x10
            unsigned long long _Facetcount;     // 0x18
            char _Pad20[4];
            bool _Xparent;                      // 0x24
        };
        static _Locimp* __cdecl _Getgloballocale();   // 0x00000001415477C4
        __forceinline const facet* _Getfacet(unsigned long long _Id) const noexcept
        {
            const facet* _Facptr = _Id < _Ptr->_Facetcount ? _Ptr->_Facetvec[_Id] : nullptr;
            if (_Facptr || !_Ptr->_Xparent)
                return _Facptr;
            const _Locimp* _Ptr0 = _Getgloballocale();
            return _Id < _Ptr0->_Facetcount ? _Ptr0->_Facetvec[_Id] : nullptr;
        }
        char _Pad00[8];
        _Locimp* _Ptr;                          // 0x08
    };
    void __cdecl _Facet_Register(locale::facet* _Pf);   // 0x000000014154778C
}

extern std::locale::id g_0000000142067EC0;   // 0x0000000142067EC0
extern const std::locale::facet* g_0000000141F6FE68;   // 0x0000000141F6FE68
unsigned long long sub_00000001407C3D60(const std::locale::facet** _Ppf, const std::locale* _Ploc);   // 0x00000001407C3D60

// 0x00000001407C3980
const std::locale::facet* sub_00000001407C3980(const std::locale* _Loc)
{
    std::_Lockit _Lock(0);
    const std::locale::facet* const _Psave0 = g_0000000141F6FE68;
    const std::locale::facet* _Psave = _Psave0;
    const unsigned long long _Id = g_0000000142067EC0;
    const std::locale::facet* _Pf = _Loc->_Getfacet(_Id);
    if (!_Pf)
    {
        if (_Psave0)
            _Pf = _Psave0;
        else if (sub_00000001407C3D60(&_Psave, _Loc) == static_cast<unsigned long long>(-1))
            abort();
        else
        {
            std::locale::facet* _Pfmod = const_cast<std::locale::facet*>(_Psave);
            std::_Facet_Register(_Pfmod);
            _Pfmod->_Incref();
            g_0000000141F6FE68 = _Pfmod;
            _Pf = _Pfmod;
        }
    }
    return _Pf;
}
