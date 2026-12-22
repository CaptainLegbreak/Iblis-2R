#include <fstream>

extern "C" size_t __cdecl fwrite(const void* pBuffer, size_t nSize, size_t nCount, FILE* pFile);   // 0x0000000141581384

// std::filebuf as the toolset lays it out, under a name of its own: the base class has an xsputn too.
struct FileBuffer_14139C300 : std::streambuf
{
    const std::codecvt<char, char, _Mbstatet>* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    _Mbstatet _State;
    bool _Closef;
    FILE* _Myfile;
    char* _Set_eback;
    char* _Set_egptr;

    std::streamsize WriteCharacters(const char* _Ptr, std::streamsize _Count);
};

// std::filebuf::xsputn.
// 0x000000014139C300
std::streamsize FileBuffer_14139C300::WriteCharacters(const char* _Ptr, std::streamsize _Count)
{
    if (_Pcvt)
        return std::streambuf::xsputn(_Ptr, _Count);

    const std::streamsize _Start_count = _Count;
    std::streamsize _Size = _Pnavail();
    if (0 < _Count && 0 < _Size)
    {
        if (_Count < _Size)
            _Size = _Count;
        std::char_traits<char>::copy(pptr(), _Ptr, static_cast<size_t>(_Size));
        _Ptr += _Size;
        _Count -= _Size;
        pbump(static_cast<int>(_Size));
    }

    if (0 < _Count && _Myfile)
        _Count -= fwrite(_Ptr, sizeof(char), static_cast<size_t>(_Count), _Myfile);

    return _Start_count - _Count;
}
