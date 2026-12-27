// winrt::to_hresult from C++/WinRT 2.0.190620.2 (cppwinrt/winrt/base.h of the Windows SDK 10.0.19041, MIT licence): the
// version string of the same release is in the image. The body is the header's, the types are its own.
// iblis: std:c++17
#include <../cppwinrt/winrt/base.h>

typedef int32_t (__stdcall* Handler_140B44E30)(void* address);
extern "C" Handler_140B44E30 g_0000000141E81218;   // 0x0000000141E81218

extern "C"
{
    int32_t __stdcall WINRT_SetRestrictedErrorInfo(void* info) noexcept;   // 0x0000000141517A69
    int32_t __stdcall WINRT_GetRestrictedErrorInfo(void** info) noexcept;   // 0x0000000141517A81
    int32_t __stdcall WINRT_RoOriginateLanguageException(int32_t error, void* message, void* exception) noexcept;   // 0x0000000141517A7B
    int32_t __stdcall WINRT_WindowsDeleteString(void* string) noexcept;   // 0x0000000141517A63
    int32_t __stdcall WINRT_WindowsPreallocateStringBuffer(uint32_t length, wchar_t** charBuffer, void** bufferHandle) noexcept;   // 0x0000000141517A5D
    int32_t __stdcall WINRT_WindowsPromoteStringBuffer(void* bufferHandle, void** string) noexcept;   // 0x0000000141517A75
    int32_t __stdcall WINRT_MultiByteToWideChar(uint32_t codepage, uint32_t flags, char const* in_string, int32_t in_size, wchar_t* out_string, int32_t out_size) noexcept;   // 0x00000001414A9B60
    void __stdcall WINRT_SysFreeString(winrt::impl::bstr string) noexcept;   // 0x0000000141517032
}
namespace winrt
{
    [[noreturn]] void throw_hresult(hresult const result);   // 0x0000000140B44C30
}

// The header's hresult_error, with the two members used here written out again: whole-program optimization inlined
// to_abi into every handler of the game's build, which the header's own copy doesn't do for a single unit.
struct Error_140B44E30
{
    Error_140B44E30(winrt::hresult const code, winrt::hstring const& message) noexcept : m_code(code)
    {
        originate(code, winrt::get_abi(message));
    }

    __forceinline winrt::hresult to_abi() const noexcept
    {
        if (m_info)
        {
            WINRT_SetRestrictedErrorInfo(m_info.get());
        }

        return m_code;
    }

private:
    void originate(winrt::hresult const code, void* message) noexcept
    {
        WINRT_VERIFY(WINRT_RoOriginateLanguageException(code, message, nullptr));
        WINRT_VERIFY_(winrt::impl::error_ok, WINRT_GetRestrictedErrorInfo(m_info.put_void()));
    }

    winrt::impl::bstr_handle m_debug_reference;                    // 0x00
    uint32_t const m_debug_magic{ 0xAABBCCDD };                    // 0x08
    winrt::hresult m_code{ winrt::impl::error_fail };              // 0x0C
    winrt::com_ptr<winrt::impl::IRestrictedErrorInfo> m_info;      // 0x10
};

// 0x0000000140B44E30
winrt::hresult sub_0000000140B44E30() noexcept
{
    using namespace winrt;
    if (g_0000000141E81218)
    {
        return g_0000000141E81218(_ReturnAddress());
    }

    try
    {
        throw;
    }
    catch (hresult_error const& e)
    {
        return reinterpret_cast<Error_140B44E30 const&>(e).to_abi();
    }
    catch (std::bad_alloc const&)
    {
        return impl::error_bad_alloc;
    }
    catch (std::out_of_range const& e)
    {
        return Error_140B44E30(impl::error_out_of_bounds, to_hstring(e.what())).to_abi();
    }
    catch (std::invalid_argument const& e)
    {
        return Error_140B44E30(impl::error_invalid_argument, to_hstring(e.what())).to_abi();
    }
    catch (std::exception const& e)
    {
        return Error_140B44E30(impl::error_fail, to_hstring(e.what())).to_abi();
    }
}
