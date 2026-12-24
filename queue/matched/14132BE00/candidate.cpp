#include <locale>

// std::codecvt<wchar_t, char, mbstate_t> as the toolset lays it out, under a name of its own: the library's is a full specialisation,
// whose member can't be instantiated here by itself.
struct WideConverter_14132BE00 : std::codecvt_base
{
    _Cvtvec _Cvt;                           // 0x10

    result Decode(mbstate_t&, const char* _First1, const char* _Last1, const char*& _Mid1, wchar_t* _First2, wchar_t* _Last2, wchar_t*& _Mid2) const;
};

// std::codecvt<wchar_t, char, mbstate_t>::do_in.
// 0x000000014132BE00
std::codecvt_base::result WideConverter_14132BE00::Decode(mbstate_t&, const char* _First1, const char* _Last1, const char*& _Mid1, wchar_t* _First2, wchar_t* _Last2, wchar_t*& _Mid2) const
{
    mbstate_t _Mystate{};
    _Mid1 = _First1;
    _Mid2 = _First2;
    for (;;)
    {
        if (_Mid1 == _Last1)
            return ok;

        if (_Mid2 == _Last2)
            return partial;

        int _Bytes = _Mbrtowc(_Mid2, _Mid1, static_cast<size_t>(_Last1 - _Mid1), &_Mystate, &_Cvt);
        switch (_Bytes)
        {
        case -2: // partial conversion
            return partial;

        case -1: // failed conversion
            return error;

        case 0: // converted NULL character
            _Bytes = 1;
            // [[fallthrough]];

        default: // converted some other character
            _Mid1 += _Bytes;
            ++_Mid2;
            break;
        }
    }
}
