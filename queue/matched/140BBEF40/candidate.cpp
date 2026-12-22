// C++/WinRT's throw_hresult: throws the exception class that stands for the error code. Without /EH the constructors are
// called and the throw spelled out by hand.
struct _s__ThrowInfo;
typedef const _s__ThrowInfo _ThrowInfo;
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_140BBEF40
{
    unsigned long long q00;
    unsigned long long q08;
    unsigned long long q10;
};
struct D2UnknownExceptionStrc;
D2UnknownExceptionStrc* sub_0000000140BBEC20(D2UnknownExceptionStrc* pError);   // 0x0000000140BBEC20
extern "C" _ThrowInfo g_0000000141984E38;   // 0x0000000141984E38
void* sub_0000000140BBED80(void* p);   // 0x0000000140BBED80
extern "C" _ThrowInfo g_0000000141985238;   // 0x0000000141985238
void* sub_0000000140BBEDE0(void* p);   // 0x0000000140BBEDE0
extern "C" _ThrowInfo g_0000000141984EC0;   // 0x0000000141984EC0
void* sub_0000000140BBEE00(void* p);   // 0x0000000140BBEE00
extern "C" _ThrowInfo g_0000000141985020;   // 0x0000000141985020
void* sub_0000000140BBEE20(void* p);   // 0x0000000140BBEE20
extern "C" _ThrowInfo g_00000001419851E0;   // 0x00000001419851E0
void* sub_0000000140BBEE40(void* p);   // 0x0000000140BBEE40
extern "C" _ThrowInfo g_0000000141985218;   // 0x0000000141985218
void* sub_0000000140BBEE60(void* p);   // 0x0000000140BBEE60
extern "C" _ThrowInfo g_0000000141984FA8;   // 0x0000000141984FA8
void* sub_0000000140BBEE80(void* p);   // 0x0000000140BBEE80
extern "C" _ThrowInfo g_00000001419850E8;   // 0x00000001419850E8
void* sub_0000000140BBEEA0(void* p);   // 0x0000000140BBEEA0
extern "C" _ThrowInfo g_0000000141984D48;   // 0x0000000141984D48
void* sub_0000000140BBEEC0(void* p);   // 0x0000000140BBEEC0
extern "C" _ThrowInfo g_0000000141984F48;   // 0x0000000141984F48
void* sub_0000000140BBEEE0(void* p);   // 0x0000000140BBEEE0
extern "C" _ThrowInfo g_0000000141984F88;   // 0x0000000141984F88
void* sub_0000000140BBEF00(void* p);   // 0x0000000140BBEF00
extern "C" _ThrowInfo g_0000000141984F68;   // 0x0000000141984F68
struct Unk140BBEF20;
Unk140BBEF20* sub_0000000140BBEF20(Unk140BBEF20* pError);   // 0x0000000140BBEF20
extern "C" _ThrowInfo g_0000000141984F28;   // 0x0000000141984F28
void sub_0000000140BBECB0(void* p, int nId);   // 0x0000000140BBECB0
extern "C" _ThrowInfo g_0000000141985000;   // 0x0000000141985000

// 0x0000000140BBEF40
__declspec(noreturn) void sub_0000000140BBEF40(int nResult)
{
    if (nResult == (int)0x8007000E)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEC20((D2UnknownExceptionStrc*)&tError);
        _CxxThrowException(&tError, &g_0000000141984E38);
    }
    if (nResult == (int)0x80070005)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBED80(&tError);
        _CxxThrowException(&tError, &g_0000000141985238);
    }
    if (nResult == (int)0x8001010E)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEDE0(&tError);
        _CxxThrowException(&tError, &g_0000000141984EC0);
    }
    if (nResult == (int)0x80004001)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEE00(&tError);
        _CxxThrowException(&tError, &g_0000000141985020);
    }
    if (nResult == (int)0x80070057)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEE20(&tError);
        _CxxThrowException(&tError, &g_00000001419851E0);
    }
    if (nResult == (int)0x8000000B)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEE40(&tError);
        _CxxThrowException(&tError, &g_0000000141985218);
    }
    if (nResult == (int)0x80004002)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEE60(&tError);
        _CxxThrowException(&tError, &g_0000000141984FA8);
    }
    if (nResult == (int)0x80040111)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEE80(&tError);
        _CxxThrowException(&tError, &g_00000001419850E8);
    }
    if (nResult == (int)0x8000000C)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEEA0(&tError);
        _CxxThrowException(&tError, &g_0000000141984D48);
    }
    if (nResult == (int)0x8000000E)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEEC0(&tError);
        _CxxThrowException(&tError, &g_0000000141984F48);
    }
    if (nResult == (int)0x8000000D)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEEE0(&tError);
        _CxxThrowException(&tError, &g_0000000141984F88);
    }
    if (nResult == (int)0x80000018)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEF00(&tError);
        _CxxThrowException(&tError, &g_0000000141984F68);
    }
    if (nResult == (int)0x800704C7)
    {
        Error_140BBEF40 tError;
        sub_0000000140BBEF20((Unk140BBEF20*)&tError);
        _CxxThrowException(&tError, &g_0000000141984F28);
    }
    {
        Error_140BBEF40 tError;
        sub_0000000140BBECB0(&tError, nResult);
        _CxxThrowException(&tError, &g_0000000141985000);
    }
}
