// 0x000000014139D070  std::basic_filebuf<char>::_Init: resets the stream buffer and points its get and put areas
// inside the C stream's own buffer.

struct _iobuf;
extern "C" int __cdecl _get_stream_buffer_pointers(_iobuf* pFile, char*** pppBase, char*** pppPtr, int** ppCount);

struct _Mbstatet_14139D070
{
    unsigned long _Wchar;
    unsigned short _Byte;
    unsigned short _State;
};

extern unsigned long long g_0000000141F71B00;   // 0x0000000141F71B00
// iblis: differs it is the filebuf initial state, an _Mbstatet (8 bytes) copied whole into _State

struct FileBuf_14139D070
{
    void* pVtbl;                    // 0x00
    char* _Gfirst;                  // 0x08
    char* _Pfirst;                  // 0x10
    char** _IGfirst;                // 0x18
    char** _IPfirst;                // 0x20
    char* _Gnext;                   // 0x28
    char* _Pnext;                   // 0x30
    char** _IGnext;                 // 0x38
    char** _IPnext;                 // 0x40
    int _Gcount;                    // 0x48
    int _Pcount;                    // 0x4C
    int* _IGcount;                  // 0x50
    int* _IPcount;                  // 0x58
    void* _Plocale;                 // 0x60
    void* _Pcvt;                    // 0x68
    char _Mychar;                   // 0x70
    bool _Wrotesome;                // 0x71
    _Mbstatet_14139D070 _State;     // 0x74
    bool _Closef;                   // 0x7C
    _iobuf* _Myfile;                // 0x80

    void setp(char* _First, char* _Last)
    {
        *_IPfirst = _First;
        *_IPnext = _First;
        *_IPcount = static_cast<int>(_Last - _First);
    }
    void setg(char* _First, char* _Next, char* _Last)
    {
        *_IGfirst = _First;
        *_IGnext = _Next;
        *_IGcount = static_cast<int>(_Last - _Next);
    }
    void _BaseInit()
    {
        _IGfirst = &_Gfirst;
        _IPfirst = &_Pfirst;
        _IGnext = &_Gnext;
        _IPnext = &_Pnext;
        _IGcount = &_Gcount;
        _IPcount = &_Pcount;
        setp(nullptr, nullptr);
        setg(nullptr, nullptr, nullptr);
    }
    void _BaseInit(char** _Gf, char** _Gn, int* _Gc, char** _Pf, char** _Pn, int* _Pc)
    {
        _IGfirst = _Gf;
        _IPfirst = _Pf;
        _IGnext = _Gn;
        _IPnext = _Pn;
        _IGcount = _Gc;
        _IPcount = _Pc;
    }

    void _Init(_iobuf* _File, int _Which);
};

// 0x000000014139D070
void FileBuf_14139D070::_Init(_iobuf* _File, int _Which)
{
    _Closef = _Which == 1;
    _Wrotesome = false;
    _BaseInit();
    if (_File)
    {
        char** _Pb = nullptr;
        char** _Pn = nullptr;
        int* _Nr = nullptr;
        _get_stream_buffer_pointers(_File, &_Pb, &_Pn, &_Nr);
        int* _Nw = _Nr;
        _BaseInit(_Pb, _Pn, _Nr, _Pb, _Pn, _Nw);
    }
    _State = (*(_Mbstatet_14139D070*)&g_0000000141F71B00);
    _Myfile = _File;
    _Pcvt = nullptr;
}
