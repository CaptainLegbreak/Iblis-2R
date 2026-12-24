// std::basic_stringbuf<char>::seekpos (MSVC STL), on the stream buffer's indirect pointer layout: moves the get and
// put positions to an absolute offset within the high-water mark, or fails with -1.
struct Mbstatet_1412CBB60
{
    unsigned long _Wchar;
    unsigned short _Byte, _State;
};

struct Fpos_1412CBB60
{
    long long _Myoff;   // 0x00
    long long _Fpos;   // 0x08
    Mbstatet_1412CBB60 _Mystate;   // 0x10

    Fpos_1412CBB60(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate() {}
    operator long long() const { return _Myoff + _Fpos; }
};

struct Stringbuf_1412CBB60
{
    void* pVtbl;   // 0x00
    char* _Gfirst;   // 0x08
    char* _Pfirst;   // 0x10
    char** _IGfirst;   // 0x18
    char** _IPfirst;   // 0x20
    char* _Gnext;   // 0x28
    char* _Pnext;   // 0x30
    char** _IGnext;   // 0x38
    char** _IPnext;   // 0x40
    int _Gcount;   // 0x48
    int _Pcount;   // 0x4C
    int* _IGcount;   // 0x50
    int* _IPcount;   // 0x58
    void* _Plocale;   // 0x60
    char* _Seekhigh;   // 0x68

    char* eback() const { return *_IGfirst; }
    char* gptr() const { return *_IGnext; }
    char* pptr() const { return *_IPnext; }
    char* epptr() const { return *_IPnext + *_IPcount; }
    void setg(char* _First, char* _Next, char* _Last)
    {
        *_IGfirst = _First;
        *_IGnext = _Next;
        *_IGcount = static_cast<int>(_Last - _Next);
    }
    void setp(char* _First, char* _Next, char* _Last)
    {
        *_IPfirst = _First;
        *_IPnext = _Next;
        *_IPcount = static_cast<int>(_Last - _Next);
    }

    Fpos_1412CBB60 sub_00000001412CBB60(Fpos_1412CBB60 _Pos, int _Mode);
};

// 0x00000001412CBB60
Fpos_1412CBB60 Stringbuf_1412CBB60::sub_00000001412CBB60(Fpos_1412CBB60 _Pos, int _Mode)
{
    const auto _Off = static_cast<long long>(_Pos);
    const auto _Gptr_old = gptr();
    const auto _Pptr_old = pptr();
    if (_Pptr_old && _Seekhigh < _Pptr_old)
        _Seekhigh = _Pptr_old;

    const auto _Seeklow = eback();
    const auto _Seekdist = _Seekhigh - _Seeklow;
    if (static_cast<unsigned long long>(_Off) > static_cast<unsigned long long>(_Seekdist))
        return Fpos_1412CBB60(-1);

    if (_Off != 0 && (((_Mode & 1) && !_Gptr_old) || ((_Mode & 2) && !_Pptr_old)))
        return Fpos_1412CBB60(-1);

    const auto _Newptr = _Seeklow + _Off;
    if ((_Mode & 1) && _Gptr_old)
        setg(_Seeklow, _Newptr, _Seekhigh);

    if ((_Mode & 2) && _Pptr_old)
        setp(_Seeklow, _Newptr, epptr());

    return Fpos_1412CBB60(_Off);
}
