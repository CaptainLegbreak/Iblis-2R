struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_0000000141558B50[];   // 0x0000000141558B50

struct Exception_140B46E60
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    Exception_140B46E60(const Exception_140B46E60& other)
        : pVtbl(g_0000000141557A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Code_140B46E60
{
    void* pValue;
    void* pCategory;
};

struct SystemError_140B46E60 : Exception_140B46E60
{
    Code_140B46E60 tCode;           // 0x18

    SystemError_140B46E60(const SystemError_140B46E60& other);
};

// 0x0000000140B46E60
SystemError_140B46E60::SystemError_140B46E60(const SystemError_140B46E60& other)
    : Exception_140B46E60(other)
{
    pVtbl = g_0000000141558B50;
    tCode = other.tCode;
}
