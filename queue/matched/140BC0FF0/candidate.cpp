// iblis: std:c++17
// iblis: eh:sc
// std::_System_error's constructor: runtime_error with "<message>: <the code's own message>", and the code beside it.
struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};
extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern "C" void __std_exception_destroy(__std_exception_data* p);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E5B40[];   // 0x00000001415E5B40
extern void* g_00000001415E6B50[];   // 0x00000001415E6B50

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes) noexcept;   // 0x00000001407C3A90
struct String_140BC1380;
String_140BC1380* sub_0000000140BC1380(String_140BC1380* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140BC1380
struct Value_140BC0FF0
{
    union Buffer
    {
        Buffer() {}
        ~Buffer() {}
        char aBuf[16];
        char* pPtr;
    } b;                                    // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18
    Value_140BC0FF0() {}
};

extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nBytes);
#pragma intrinsic(memcpy)
struct String_140BC0FF0 : Value_140BC0FF0
{
    String_140BC0FF0(const String_140BC0FF0& tOther) ;   // 0x0000000140BC12E0
    String_140BC0FF0(String_140BC0FF0&& tOther)
    {
        memcpy(this, &tOther, 32);
        tOther.nSize = 0;
        tOther.nRes = 15;
        tOther.b.aBuf[0] = 0;
    }
    ~String_140BC0FF0()
    {
        if (nRes >= 16)
            sub_00000001407C3A90(b.pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        b.aBuf[0] = 0;
    }
    bool empty() const { return nSize == 0; }
    const char* c_str() const
    {
        const char* p = b.aBuf;
        if (nRes >= 16)
            p = b.pPtr;
        return p;
    }
    void append(const char* p, unsigned long long n) { sub_0000000140BC1380((String_140BC1380*)this, p, n); }
    void append(const String_140BC0FF0& t) { append(t.c_str(), t.nSize); }
};

struct Category_140BC0FF0
{
    virtual ~Category_140BC0FF0();
    virtual const char* name() const;
    virtual String_140BC0FF0 message(int nValue) const;   // 0x10
};

struct Code_140BC0FF0
{
    int nValue;                             // 0x00
    const Category_140BC0FF0* pCategory;    // 0x08

    String_140BC0FF0 message() const { return pCategory->message(nValue); }
};

struct Exception_140BC0FF0
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    explicit Exception_140BC0FF0(const char* sz) : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_data tInit = { sz, true };
        __std_exception_copy(&tInit, &_Data);
    }
    ~Exception_140BC0FF0()
    {
        pVtbl = g_00000001415E5A80;
        __std_exception_destroy(&_Data);
    }
};

struct RuntimeError_140BC0FF0 : Exception_140BC0FF0
{
    explicit RuntimeError_140BC0FF0(const String_140BC0FF0& t) : Exception_140BC0FF0(t.c_str()) { pVtbl = g_00000001415E5B40; }
};

struct SystemError_140BC0FF0 : RuntimeError_140BC0FF0
{
    Code_140BC0FF0 tCode;           // 0x18

    static String_140BC0FF0 MakeString(Code_140BC0FF0 tCode, String_140BC0FF0 tMessage)
    {
        if (!tMessage.empty())
            tMessage.append(": ", 2);
        tMessage.append(tCode.message());
        return tMessage;
    }
    SystemError_140BC0FF0(Code_140BC0FF0 tCode, const String_140BC0FF0& tMessage);
};

// 0x0000000140BC0FF0
SystemError_140BC0FF0::SystemError_140BC0FF0(Code_140BC0FF0 tCode_, const String_140BC0FF0& tMessage)
    : RuntimeError_140BC0FF0(MakeString(tCode_, tMessage))
{
    pVtbl = g_00000001415E6B50;
    tCode = tCode_;
}
