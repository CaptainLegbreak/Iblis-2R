struct _EXCEPTION_POINTERS;
typedef long (__stdcall* LPTOP_LEVEL_EXCEPTION_FILTER)(_EXCEPTION_POINTERS* pExceptionInfo);

extern "C" __declspec(dllimport) LPTOP_LEVEL_EXCEPTION_FILTER __stdcall SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter);

extern "C" long __stdcall __scrt_unhandled_exception_filter(_EXCEPTION_POINTERS* pPointers);   // 0x000000014156F1A0

// 0x000000014156F190
extern "C" void __cdecl __scrt_set_unhandled_exception_filter()
{
    SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
}
