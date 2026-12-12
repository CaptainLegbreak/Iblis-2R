typedef unsigned long long uintptr_t;

extern "C" __declspec(noreturn) void __cdecl _invoke_watson(const wchar_t* pszExpression, const wchar_t* pszFunction, const wchar_t* pszFile, unsigned int nLine, uintptr_t pReserved);

typedef void (*Hook_1407C1FA0)();

extern Hook_1407C1FA0 g_0000000141D65618;   // 0x0000000141D65618

struct Fatal_1407C1FA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Report();
};

// 0x00000001407C1FA0
void sub_00000001407C1FA0(Fatal_1407C1FA0* pFatal)
{
    if (g_0000000141D65618 != nullptr)
    {
        g_0000000141D65618();
    }
    pFatal->Report();
    _invoke_watson(nullptr, nullptr, nullptr, 0, 0);
}
