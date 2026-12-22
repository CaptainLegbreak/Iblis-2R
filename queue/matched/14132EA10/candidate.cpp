#include <stdlib.h>
#include <string.h>

extern "C" void __cdecl free(void* pBlock);   // 0x000000014157AA04
// iblis: differs the runtime's free under its own name
extern "C" void* __cdecl malloc(size_t nSize);   // 0x0000000141585E48
// iblis: differs the runtime's malloc under its own name

// std::_Yarn<char>, the toolset's holder of a C string: the class has two operator=, so it is written out here.
struct Yarn_14132EA10
{
    char* _Myptr;                           // 0x00
    char _Nul;                              // 0x08

    void _Tidy() noexcept
    {
        if (_Myptr)
            free(_Myptr);
        _Myptr = nullptr;
    }
    Yarn_14132EA10& Assign(const char* _Right) noexcept;
};

// 0x000000014132EA10
Yarn_14132EA10& Yarn_14132EA10::Assign(const char* _Right) noexcept
{
    if (_Myptr != _Right)
    {
        _Tidy();
        if (_Right)
        {
            const char* _Ptr = _Right;
            while (*_Ptr != char{})
                ++_Ptr;
            const auto _Count = (++_Ptr - _Right) * sizeof(char);
            _Myptr = static_cast<char*>(malloc(_Count));
            if (_Myptr)
                memcpy(_Myptr, _Right, _Count);
        }
    }
    return *this;
}
