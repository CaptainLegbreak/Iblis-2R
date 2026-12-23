#include <cwchar>

struct Codecvt_14132E030;

// codecvt<char16_t, char, mbstate_t>::do_out, after the Microsoft STL's xlocale (Apache 2.0 with LLVM exception): converts
// UTF-16 in [pFirst1, pLast1) to UTF-8 in [pFirst2, pLast2). The state keeps the first half of a surrogate pair.
// 0 ok, 1 partial, 2 error.
// 0x000000014132E120
int sub_000000014132E120(const Codecvt_14132E030* pThis, mbstate_t& _State, const char16_t* _First1, const char16_t* _Last1,
    const char16_t*& _Mid1, char* _First2, char* _Last2, char*& _Mid2)
{
    unsigned short* _Pstate = reinterpret_cast<unsigned short*>(&_State);
    _Mid1 = _First1;
    _Mid2 = _First2;

    while (_Mid1 != _Last1 && _Mid2 != _Last2)
    {
        unsigned long _Ch;
        const unsigned short _Ch1 = static_cast<unsigned short>(*_Mid1);
        bool _Save = false;

        if (1 < *_Pstate)
        {
            if (_Ch1 < 0xdc00u || 0xe000u <= _Ch1)
                return 2;
            _Ch = static_cast<unsigned long>((*_Pstate << 10) | (_Ch1 - 0xdc00));
        }
        else if (0xd800u <= _Ch1 && _Ch1 < 0xdc00u)
        {
            _Ch = static_cast<unsigned long>((_Ch1 - 0xd800 + 0x0040) << 10);
            _Save = true;
        }
        else
            _Ch = _Ch1;

        char _By;
        int _Nextra;

        if (_Ch < 0x0080u)
        {
            _By = static_cast<char>(_Ch);
            _Nextra = 0;
        }
        else if (_Ch < 0x0800u)
        {
            _By = static_cast<char>(0xc0 | _Ch >> 6);
            _Nextra = 1;
        }
        else if (_Ch < 0x10000u)
        {
            _By = static_cast<char>(0xe0 | _Ch >> 12);
            _Nextra = 2;
        }
        else
        {
            _By = static_cast<char>(0xf0 | _Ch >> 18);
            _Nextra = 3;
        }

        int _Nput = _Nextra < 3 ? _Nextra + 1 : _Save ? 1 : 3;

        if (_Last2 - _Mid2 < _Nput)
            break;

        ++_Mid1;
        if (_Save || _Nextra < 3)
        {
            *_Mid2++ = _By;
            --_Nput;
        }

        for (; 0 < _Nput; --_Nput)
            *_Mid2++ = static_cast<char>((_Ch >> 6 * --_Nextra & 0x3f) | 0x80);

        *_Pstate = static_cast<unsigned short>(_Save ? _Ch >> 10 : 1);
    }

    return _First1 == _Mid1 ? 1 : 0;
}
