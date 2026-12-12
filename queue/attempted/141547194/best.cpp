// A std::exception-derived error built from a message: the base constructor copies the message, then the derived
// vtable is installed.

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E5AF8[];   // 0x00000001415E5AF8

struct Exception_141547194
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    explicit Exception_141547194(const char* szMessage) : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_data tInit = { szMessage, true };
        __std_exception_copy(&tInit, &_Data);
    }
};

struct Error_141547194 : Exception_141547194
{
    explicit Error_141547194(const char* szMessage);
};

// 0x0000000141547194
Error_141547194::Error_141547194(const char* szMessage) : Exception_141547194(szMessage)
{
    pVtbl = g_00000001415E5AF8;
}
