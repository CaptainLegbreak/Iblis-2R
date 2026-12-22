#include <fstream>

extern "C" size_t __cdecl _fread_nolock(void* pBuffer, size_t nSize, size_t nCount, FILE* pFile);   // 0x0000000141582E5C

// std::filebuf as the toolset lays it out, under a name of its own: the base class has an xsgetn too.
struct FileBuffer_14139C430 : std::streambuf
{
    const std::codecvt<char, char, _Mbstatet>* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    _Mbstatet _State;
    bool _Closef;
    FILE* _Myfile;
    char* _Set_eback;
    char* _Set_egptr;

    void _Reset_back()
    {
        if (eback() == &_Mychar)
            setg(_Set_eback, _Set_eback, _Set_egptr);
    }

    std::streamsize ReadCharacters(char* _Ptr, std::streamsize _Count);
};

// std::filebuf::xsgetn.
// 0x000000014139C430
std::streamsize FileBuffer_14139C430::ReadCharacters(char* _Ptr, std::streamsize _Count)
{
    if (_Count <= 0)
        return 0;
    if (_Pcvt)
        return std::streambuf::xsgetn(_Ptr, _Count);

    size_t _Count_s = static_cast<size_t>(_Count);
    const std::streamsize _Start_count = _Count;
    const size_t _Available = static_cast<size_t>(_Gnavail());
    if (0 < _Available)
    {
        const size_t _Read_size = (std::min)(_Count_s, _Available);
        std::char_traits<char>::copy(_Ptr, gptr(), _Read_size);
        _Ptr += _Read_size;
        _Count_s -= _Read_size;
        gbump(static_cast<int>(_Read_size));
    }

    if (_Myfile)
    {
        _Reset_back();
        const size_t _Read_size = 4095;
        while (_Read_size < _Count_s)
        {
            const size_t _Actual_read = _fread_nolock(_Ptr, sizeof(char), _Read_size, _Myfile);
            _Ptr += _Actual_read;
            _Count_s -= _Actual_read;
            if (_Actual_read != _Read_size)
                return static_cast<std::streamsize>(_Start_count - _Count_s);
        }
        if (0 < _Count_s)
            _Count_s -= _fread_nolock(_Ptr, sizeof(char), _Count_s, _Myfile);
    }
    return static_cast<std::streamsize>(_Start_count - _Count_s);
}
