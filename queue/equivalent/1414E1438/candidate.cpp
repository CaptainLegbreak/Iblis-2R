// 0x00000001414E1438  copy constructor of an exception derived from std::exception

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_000000014155A388[];   // 0x000000014155A388

struct sub_0000000140A9EFE0_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_0000000140A9EFE0_Exception(const sub_0000000140A9EFE0_Exception& other)
        : pVtbl(g_0000000141557A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Exception_1414E1438 : sub_0000000140A9EFE0_Exception
{
    Exception_1414E1438(const Exception_1414E1438& other);
};

// 0x00000001414E1438
Exception_1414E1438::Exception_1414E1438(const Exception_1414E1438& other)
    : sub_0000000140A9EFE0_Exception(other)
{
    pVtbl = g_000000014155A388;
}
