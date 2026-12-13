// The copy constructor of an exception that derives twice from std::exception and carries an error code.

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E6B50[];   // 0x00000001415E6B50
extern void* g_00000001415E6B68[];   // 0x00000001415E6B68

struct sub_0000000140B18D70_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    // std::exception's copy constructor (0x140B18D70), inlined here.
    sub_0000000140B18D70_Exception(const sub_0000000140B18D70_Exception& other)
        : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Error_140BC1140 : sub_0000000140B18D70_Exception
{
    Error_140BC1140(const Error_140BC1140& other)
        : sub_0000000140B18D70_Exception(other)
    {
        pVtbl = g_00000001415E6B50;
    }
};

struct ErrorCode_140BC1140
{
    int nValue;                     // 0x00
    const void* pCategory;          // 0x08
};

struct CodedError_140BC1140 : Error_140BC1140
{
    ErrorCode_140BC1140 tCode;      // 0x18

    CodedError_140BC1140(const CodedError_140BC1140& other);
};

// 0x0000000140BC1140
CodedError_140BC1140::CodedError_140BC1140(const CodedError_140BC1140& other)
    : Error_140BC1140(other), tCode(other.tCode)
{
    pVtbl = g_00000001415E6B68;
}
