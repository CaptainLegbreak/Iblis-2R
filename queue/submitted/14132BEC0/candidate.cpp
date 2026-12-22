#include <xlocinfo.h>
#include <cstring>
#include <climits>

struct Codecvt_14132BEC0
{
    void* pVtbl;                    // 0x00
    unsigned long long nRefs;       // 0x08
    _Cvtvec tCvt;                   // 0x10
};

// codecvt<wchar_t, char, mbstate_t>::do_out: converts [pFirst1, pLast1) to bytes in [pFirst2, pLast2); converts
// through a local buffer when fewer than MB_LEN_MAX bytes are left, restoring the state if they do not fit.
// 0 ok, 1 partial, 2 error.
// 0x000000014132BEC0
int sub_000000014132BEC0(Codecvt_14132BEC0* pThis, mbstate_t& _State, const wchar_t* _First1, const wchar_t* _Last1,
    const wchar_t*& _Mid1, char* _First2, char* _Last2, char*& _Mid2)
{
    _Mid1 = _First1;
    _Mid2 = _First2;
    int _Bytes;

    while (_Mid1 != _Last1 && _Mid2 != _Last2)
    {
        if (MB_LEN_MAX <= _Last2 - _Mid2)
        {
            if ((_Bytes = _Wcrtomb(_Mid2, *_Mid1, &_State, &pThis->tCvt)) < 0)
                return 2;
            ++_Mid1;
            _Mid2 += _Bytes;
        }
        else
        {
            char _Buf[MB_LEN_MAX];
            const mbstate_t _Stsave = _State;
            _Bytes = _Wcrtomb(_Buf, *_Mid1, &_State, &pThis->tCvt);
            if (_Bytes < 0)
                return 2;

            if (_Last2 - _Mid2 < _Bytes)
            {
                _State = _Stsave;
                break;
            }

            memcpy(_Mid2, _Buf, static_cast<size_t>(_Bytes));
            ++_Mid1;
            _Mid2 += _Bytes;
        }
    }

    return _Mid1 == _Last1 ? 0 : 1;
}
