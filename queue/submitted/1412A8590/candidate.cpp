// iblis: std:c++17
// std::wstring_convert::from_bytes, from the standard library's own header.
#define _HAS_EXCEPTIONS 0
#include <new>
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};
struct DefaultAllocator : IAllocator
{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140B42F80
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140B42FD0
    int Slot3() override;                                                          // 0x0000000140078600
    void Free(void* pMemory) override;                                             // 0x0000000140B430B0
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140B430C0
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;              // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
void* operator new(size_t nSize)
{
    void* pNew = GetAllocator()->Allocate(nSize, 16);
    if (!pNew)
        return nullptr;
    return pNew;
}

// The library's throw helper: the link gave each of its two callers a copy with the text folded in, then folded the copies.
template <int nCaller> [[noreturn]] void ThrowBadConversion();   // 0x00000001412A5830
// iblis: differs the standard library's _Throw_range_error("bad conversion")
#include <stdexcept>
#include <locale>
#include <codecvt>
#include <string>
// The parts of the standard library that the game calls through shared copies.
namespace std
{
[[noreturn]] void __cdecl _Xlength_error(const char* szMessage);   // 0x00000001414B8D88
[[noreturn]] void __cdecl _Xout_of_range(const char* szMessage);   // 0x00000001414B8DAC
extern _Prhand _Raise_handler;   // 0x0000000141C76418
// iblis: differs the standard library's own declaration in <exception>
template <> void _Deallocate<16>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(allocator) void* _Allocate<16>(const size_t nBytes);   // 0x0000000140752F30
}

template <> std::wstring& std::wstring::append(const unsigned long long nCount, const wchar_t nChar);   // 0x00000001412A8920
// The other overload, under a name of its own.
__declspec(noalias) std::wstring& AppendText(std::wstring& sText, const wchar_t* pText, unsigned long long nCount);   // 0x00000001412A8AA0
// iblis: differs std::wstring::append(const wchar_t*, size_t) itself, as this unit names it

typedef std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> wstring_convert;

// The library's own text for the class the game uses.
// 0x00000001412A8590
template <> std::wstring wstring_convert::from_bytes(const char* _First, const char* _Last)
{
    wide_string _Wbuf;
    wide_string _Wstr;
    const char* _First_sav = _First;

    if (!_Has_state)
        _State = state_type{};

    _Wbuf.append(_BUF_INC, wchar_t{});
    for (_Nconv = 0; _First != _Last; _Nconv = static_cast<size_t>(_First - _First_sav))
    {
        wchar_t* _Dest = &_Wbuf[0];
        wchar_t* _Dnext;

        switch (_Pcvt->in(_State, _First, _Last, _First, _Dest, _Dest + _Wbuf.size(), _Dnext))
        {
        case std::codecvt_base::partial:
        case std::codecvt_base::ok:
            if (_Dest < _Dnext)
                AppendText(_Wstr, _Dest, static_cast<size_t>(_Dnext - _Dest));
            else if (_Wbuf.size() < _BUF_MAX)
                _Wbuf.append(_BUF_INC, wchar_t{});
            else if (_Has_werr)
                return _Werr;
            else
                ThrowBadConversion<0>();
            break;

        case std::codecvt_base::noconv:
            for (; _First != _Last; ++_First)
                _Wstr.push_back(static_cast<wchar_t>(static_cast<unsigned char>(*_First)));
            break;

        default:
            if (_Has_werr)
                return _Werr;
            else
                ThrowBadConversion<1>();
        }
    }
    return _Wstr;
}

// Makes the compiler emit the member above; not in the game.
auto Emit_1412A8590()
{
    return static_cast<std::wstring (wstring_convert::*)(const char*, const char*)>(&wstring_convert::from_bytes);
}
