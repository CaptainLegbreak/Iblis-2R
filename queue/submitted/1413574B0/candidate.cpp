// std::basic_stringbuf<char>::overflow (MSVC STL), written out because link-time code generation inlined
// std::allocator<char>::allocate/deallocate here around calls to std::_Allocate (0x1407C3B00) and
// std::_Deallocate (0x1407C3A90).
void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Stringbuf_1413574B0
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
    int _Mystate;   // 0x70

    char* eback() const { return *_IGfirst; }
    char* gptr() const { return *_IGnext; }
    char* pptr() const { return *_IPnext; }
    char* epptr() const { return *_IPnext + *_IPcount; }
    char* _Pninc()
    {
        --*_IPcount;
        return (*_IPnext)++;
    }
    void setp(char* _First, char* _Next, char* _Last)
    {
        *_IPfirst = _First;
        *_IPnext = _Next;
        *_IPcount = static_cast<int>(_Last - _Next);
    }
    void setg(char* _First, char* _Next, char* _Last)
    {
        *_IGfirst = _First;
        *_IGnext = _Next;
        *_IGcount = static_cast<int>(_Last - _Next);
    }

    int overflow(int _Meta);
};

// 0x00000001413574B0
int Stringbuf_1413574B0::overflow(int _Meta)
{
    if (_Mystate & 2)
        return -1;
    if (_Meta == -1)
        return 0;

    const auto _Pptr = pptr();
    const auto _Epptr = epptr();
    if (_Pptr && _Pptr < _Epptr)
    {
        *_Pninc() = static_cast<char>(_Meta);
        _Seekhigh = _Pptr + 1;
        return _Meta;
    }

    unsigned long long _Oldsize = 0;
    const auto _Oldptr = eback();
    if (_Pptr)
        _Oldsize = static_cast<unsigned long long>(_Epptr - _Oldptr);

    unsigned long long _Newsize;
    if (_Oldsize < 32)
        _Newsize = 32;
    else if (_Oldsize < 0x7fffffff / 2)
        _Newsize = _Oldsize << 1;
    else if (_Oldsize < 0x7fffffff)
        _Newsize = 0x7fffffff;
    else
        return -1;

    const auto _Newptr = static_cast<char*>(sub_00000001407C3B00(_Newsize));
    memcpy(_Newptr, _Oldptr, _Oldsize);

    const auto _New_pnext = _Newptr + _Oldsize;
    _Seekhigh = _New_pnext + 1;

    setp(_Newptr, _New_pnext, _Newptr + _Newsize);
    if (_Mystate & 4)
        setg(_Newptr, nullptr, _Newptr);
    else
        setg(_Newptr, _Newptr + (gptr() - _Oldptr), _Seekhigh);

    if (_Mystate & 1)
        sub_00000001407C3A90(_Oldptr, _Oldsize);

    _Mystate |= 1;
    *_Pninc() = static_cast<char>(_Meta);
    return _Meta;
}
