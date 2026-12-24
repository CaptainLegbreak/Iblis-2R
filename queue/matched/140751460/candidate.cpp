typedef unsigned long long uintptr_t;

extern "C" __declspec(noreturn) void __cdecl _invoke_watson(const wchar_t* pszExpression, const wchar_t* pszFunction, const wchar_t* pszFile, unsigned int nLine, uintptr_t pReserved);

typedef void (*Hook_140751460)();

extern Hook_140751460 g_0000000141C76418;   // 0x0000000141C76418

struct Fatal_140751460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Report();
};

// 0x0000000140751460
void sub_0000000140751460(Fatal_140751460* pFatal)
{
    if (g_0000000141C76418 != nullptr)
    {
        g_0000000141C76418();
    }
    pFatal->Report();
    _invoke_watson(nullptr, nullptr, nullptr, 0, 0);
}
