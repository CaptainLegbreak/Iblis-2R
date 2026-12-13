struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E6B50[];   // 0x00000001415E6B50

struct Exception_140BC11A0
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    Exception_140BC11A0(const Exception_140BC11A0& other)
        : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Code_140BC11A0
{
    void* pValue;
    void* pCategory;
};

struct SystemError_140BC11A0 : Exception_140BC11A0
{
    Code_140BC11A0 tCode;           // 0x18

    SystemError_140BC11A0(const SystemError_140BC11A0& other);
};

// 0x0000000140BC11A0
SystemError_140BC11A0::SystemError_140BC11A0(const SystemError_140BC11A0& other)
    : Exception_140BC11A0(other)
{
    pVtbl = g_00000001415E6B50;
    tCode = other.tCode;
}
