// 0x000000014139CBA0  std::basic_filebuf<char> destructor: puts back the get area if it points at the putback
// character, closes the file when the buffer owns it (finishing any pending conversion, fclose, then _Init with no
// file), then runs the stream buffer's destructor.

struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);

struct _Mbstatet_14139D070
{
    unsigned long _Wchar;
    unsigned short _Byte;
    unsigned short _State;
};

extern unsigned long long g_0000000141F71B00;   // 0x0000000141F71B00
// iblis: differs it is the filebuf initial state, an _Mbstatet (8 bytes) copied whole into _State

extern void* g_0000000141802B48[];   // 0x0000000141802B48
// iblis: differs this unit declares it on its own view of the same types

struct FileBuf_14139CBA0
{
    const void* pVtbl;              // 0x00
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
    char* _Set_eback;               // 0x88
    char* _Set_egptr;               // 0x90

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
    void _BaseInitState(const _Mbstatet_14139D070& tState)
    {
        _IGfirst = &_Gfirst;
        _IPfirst = &_Pfirst;
        _IGnext = &_Gnext;
        _IPnext = &_Pnext;
        _IPcount = &_Pcount;
        _IGcount = &_Gcount;
        setp(nullptr, nullptr);
        _Mbstatet_14139D070 tCopy = tState;
        setg(nullptr, nullptr, nullptr);
        _Myfile = nullptr;
        _State = tCopy;
    }
    void _Init(_iobuf* _File, int _Which)
    {
        _Closef = _Which == 1;
        _Wrotesome = false;
        _BaseInitState((*(_Mbstatet_14139D070*)&g_0000000141F71B00));
        _Pcvt = nullptr;
    }
    void _Reset_back()
    {
        if (*_IGfirst == &_Mychar)
            setg(_Set_eback, _Set_eback, _Set_egptr);
    }
    void close();
};

struct FileBuffer_14139CF80;
bool sub_000000014139CF80(FileBuffer_14139CF80* pBuffer);   // 0x000000014139CF80

struct Object_1413578A0;
void sub_00000001413578A0(Object_1413578A0* pObject);   // 0x00000001413578A0

inline void FileBuf_14139CBA0::close()
{
    if (_Myfile)
    {
        sub_000000014139CF80((FileBuffer_14139CF80*)this);
        fclose(_Myfile);
    }
    _Init(nullptr, 2);
}

// 0x000000014139CBA0
void sub_000000014139CBA0(FileBuf_14139CBA0* pThis)
{
    pThis->pVtbl = (const char*)g_0000000141802B48;
    if (pThis->_Myfile)
        pThis->_Reset_back();
    if (pThis->_Closef)
        pThis->close();
    sub_00000001413578A0((Object_1413578A0*)pThis);
}
