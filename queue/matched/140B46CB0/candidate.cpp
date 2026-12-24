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

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_0000000141557B40[];   // 0x0000000141557B40
extern void* g_0000000141558B50[];   // 0x0000000141558B50

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0
struct String_140B47040;
String_140B47040* sub_0000000140B47040(String_140B47040* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140B47040
struct Value_140B46CB0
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
    Value_140B46CB0() {}
};

extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nBytes);
#pragma intrinsic(memcpy)
struct String_140B46CB0 : Value_140B46CB0
{
    String_140B46CB0(const String_140B46CB0& tOther) ;   // 0x0000000140B46FA0
    String_140B46CB0(String_140B46CB0&& tOther)
    {
        memcpy(this, &tOther, 32);
        tOther.nSize = 0;
        tOther.nRes = 15;
        tOther.b.aBuf[0] = 0;
    }
    ~String_140B46CB0()
    {
        if (nRes >= 16)
            sub_0000000140752EC0(b.pPtr, nRes + 1);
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
    void append(const char* p, unsigned long long n) { sub_0000000140B47040((String_140B47040*)this, p, n); }
    void append(const String_140B46CB0& t) { append(t.c_str(), t.nSize); }
};

struct Category_140B46CB0
{
    virtual ~Category_140B46CB0();
    virtual const char* name() const;
    virtual String_140B46CB0 message(int nValue) const;   // 0x10
};

struct Code_140B46CB0
{
    int nValue;                             // 0x00
    const Category_140B46CB0* pCategory;    // 0x08

    String_140B46CB0 message() const { return pCategory->message(nValue); }
};

struct Exception_140B46CB0
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    explicit Exception_140B46CB0(const char* sz) : pVtbl(g_0000000141557A80), _Data()
    {
        __std_exception_data tInit = { sz, true };
        __std_exception_copy(&tInit, &_Data);
    }
    ~Exception_140B46CB0()
    {
        pVtbl = g_0000000141557A80;
        __std_exception_destroy(&_Data);
    }
};

struct RuntimeError_140B46CB0 : Exception_140B46CB0
{
    explicit RuntimeError_140B46CB0(const String_140B46CB0& t) : Exception_140B46CB0(t.c_str()) { pVtbl = g_0000000141557B40; }
};

struct SystemError_140B46CB0 : RuntimeError_140B46CB0
{
    Code_140B46CB0 tCode;           // 0x18

    static String_140B46CB0 MakeString(Code_140B46CB0 tCode, String_140B46CB0 tMessage)
    {
        if (!tMessage.empty())
            tMessage.append(": ", 2);
        tMessage.append(tCode.message());
        return tMessage;
    }
    SystemError_140B46CB0(Code_140B46CB0 tCode, const String_140B46CB0& tMessage);
};

// 0x0000000140B46CB0
SystemError_140B46CB0::SystemError_140B46CB0(Code_140B46CB0 tCode_, const String_140B46CB0& tMessage)
    : RuntimeError_140B46CB0(MakeString(tCode_, tMessage))
{
    pVtbl = g_0000000141558B50;
    tCode = tCode_;
}
