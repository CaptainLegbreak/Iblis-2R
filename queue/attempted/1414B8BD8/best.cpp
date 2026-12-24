// A std::exception-derived error built from a message: the base constructor copies the message, then the derived
// vtable is installed.

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_0000000141557B10[];   // 0x0000000141557B10

struct Exception_1414B8BD8
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    explicit Exception_1414B8BD8(const char* szMessage) : pVtbl(g_0000000141557A80), _Data()
    {
        __std_exception_data tInit = { szMessage, true };
        __std_exception_copy(&tInit, &_Data);
    }
};

struct Error_1414B8BD8 : Exception_1414B8BD8
{
    explicit Error_1414B8BD8(const char* szMessage);
};

// 0x00000001414B8BD8
Error_1414B8BD8::Error_1414B8BD8(const char* szMessage) : Exception_1414B8BD8(szMessage)
{
    pVtbl = g_0000000141557B10;
}
