// The copy constructor of an exception that derives twice from std::exception and carries an error code.

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_0000000141558B50[];   // 0x0000000141558B50
extern void* g_0000000141558B68[];   // 0x0000000141558B68

struct sub_0000000140A9EFE0_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    // std::exception's copy constructor (0x140A9EFE0), inlined here.
    sub_0000000140A9EFE0_Exception(const sub_0000000140A9EFE0_Exception& other)
        : pVtbl(g_0000000141557A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Error_140B46E00 : sub_0000000140A9EFE0_Exception
{
    Error_140B46E00(const Error_140B46E00& other)
        : sub_0000000140A9EFE0_Exception(other)
    {
        pVtbl = g_0000000141558B50;
    }
};

struct ErrorCode_140B46E00
{
    int nValue;                     // 0x00
    const void* pCategory;          // 0x08
};

struct CodedError_140B46E00 : Error_140B46E00
{
    ErrorCode_140B46E00 tCode;      // 0x18

    CodedError_140B46E00(const CodedError_140B46E00& other);
};

// 0x0000000140B46E00
CodedError_140B46E00::CodedError_140B46E00(const CodedError_140B46E00& other)
    : Error_140B46E00(other), tCode(other.tCode)
{
    pVtbl = g_0000000141558B68;
}
