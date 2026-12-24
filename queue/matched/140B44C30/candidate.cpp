// C++/WinRT's throw_hresult: throws the exception class that stands for the error code. Without /EH the constructors are
// called and the throw spelled out by hand.
struct _s__ThrowInfo;
typedef const _s__ThrowInfo _ThrowInfo;
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_140B44C30
{
    unsigned long long q00;
    unsigned long long q08;
    unsigned long long q10;
};
struct D2UnknownExceptionStrc;
D2UnknownExceptionStrc* sub_0000000140B44910(D2UnknownExceptionStrc* pError);   // 0x0000000140B44910
extern "C" _ThrowInfo g_00000001418964C0;   // 0x00000001418964C0
void* sub_0000000140B44A70(void* p);   // 0x0000000140B44A70
extern "C" _ThrowInfo g_0000000141896900;   // 0x0000000141896900
void* sub_0000000140B44AD0(void* p);   // 0x0000000140B44AD0
extern "C" _ThrowInfo g_0000000141896600;   // 0x0000000141896600
void* sub_0000000140B44AF0(void* p);   // 0x0000000140B44AF0
extern "C" _ThrowInfo g_0000000141896688;   // 0x0000000141896688
void* sub_0000000140B44B10(void* p);   // 0x0000000140B44B10
extern "C" _ThrowInfo g_0000000141896798;   // 0x0000000141896798
void* sub_0000000140B44B30(void* p);   // 0x0000000140B44B30
extern "C" _ThrowInfo g_0000000141896920;   // 0x0000000141896920
void* sub_0000000140B44B50(void* p);   // 0x0000000140B44B50
extern "C" _ThrowInfo g_0000000141896648;   // 0x0000000141896648
void* sub_0000000140B44B70(void* p);   // 0x0000000140B44B70
extern "C" _ThrowInfo g_00000001418967D0;   // 0x00000001418967D0
void* sub_0000000140B44B90(void* p);   // 0x0000000140B44B90
extern "C" _ThrowInfo g_0000000141896460;   // 0x0000000141896460
void* sub_0000000140B44BB0(void* p);   // 0x0000000140B44BB0
extern "C" _ThrowInfo g_0000000141896570;   // 0x0000000141896570
void* sub_0000000140B44BD0(void* p);   // 0x0000000140B44BD0
extern "C" _ThrowInfo g_00000001418966A8;   // 0x00000001418966A8
void* sub_0000000140B44BF0(void* p);   // 0x0000000140B44BF0
extern "C" _ThrowInfo g_0000000141896590;   // 0x0000000141896590
struct Unk140B44C10;
Unk140B44C10* sub_0000000140B44C10(Unk140B44C10* pError);   // 0x0000000140B44C10
extern "C" _ThrowInfo g_0000000141896510;   // 0x0000000141896510
void Error_140B449A0(void* p, int nId);   // 0x0000000140B449A0
extern "C" _ThrowInfo g_0000000141896668;   // 0x0000000141896668

// 0x0000000140B44C30
__declspec(noreturn) void sub_0000000140B44C30(int nResult)
{
    if (nResult == (int)0x8007000E)
    {
        Error_140B44C30 tError;
        sub_0000000140B44910((D2UnknownExceptionStrc*)&tError);
        _CxxThrowException(&tError, &g_00000001418964C0);
    }
    if (nResult == (int)0x80070005)
    {
        Error_140B44C30 tError;
        sub_0000000140B44A70(&tError);
        _CxxThrowException(&tError, &g_0000000141896900);
    }
    if (nResult == (int)0x8001010E)
    {
        Error_140B44C30 tError;
        sub_0000000140B44AD0(&tError);
        _CxxThrowException(&tError, &g_0000000141896600);
    }
    if (nResult == (int)0x80004001)
    {
        Error_140B44C30 tError;
        sub_0000000140B44AF0(&tError);
        _CxxThrowException(&tError, &g_0000000141896688);
    }
    if (nResult == (int)0x80070057)
    {
        Error_140B44C30 tError;
        sub_0000000140B44B10(&tError);
        _CxxThrowException(&tError, &g_0000000141896798);
    }
    if (nResult == (int)0x8000000B)
    {
        Error_140B44C30 tError;
        sub_0000000140B44B30(&tError);
        _CxxThrowException(&tError, &g_0000000141896920);
    }
    if (nResult == (int)0x80004002)
    {
        Error_140B44C30 tError;
        sub_0000000140B44B50(&tError);
        _CxxThrowException(&tError, &g_0000000141896648);
    }
    if (nResult == (int)0x80040111)
    {
        Error_140B44C30 tError;
        sub_0000000140B44B70(&tError);
        _CxxThrowException(&tError, &g_00000001418967D0);
    }
    if (nResult == (int)0x8000000C)
    {
        Error_140B44C30 tError;
        sub_0000000140B44B90(&tError);
        _CxxThrowException(&tError, &g_0000000141896460);
    }
    if (nResult == (int)0x8000000E)
    {
        Error_140B44C30 tError;
        sub_0000000140B44BB0(&tError);
        _CxxThrowException(&tError, &g_0000000141896570);
    }
    if (nResult == (int)0x8000000D)
    {
        Error_140B44C30 tError;
        sub_0000000140B44BD0(&tError);
        _CxxThrowException(&tError, &g_00000001418966A8);
    }
    if (nResult == (int)0x80000018)
    {
        Error_140B44C30 tError;
        sub_0000000140B44BF0(&tError);
        _CxxThrowException(&tError, &g_0000000141896590);
    }
    if (nResult == (int)0x800704C7)
    {
        Error_140B44C30 tError;
        sub_0000000140B44C10((Unk140B44C10*)&tError);
        _CxxThrowException(&tError, &g_0000000141896510);
    }
    {
        Error_140B44C30 tError;
        Error_140B449A0(&tError, nResult);
        _CxxThrowException(&tError, &g_0000000141896668);
    }
}
