extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Exception_141452850
{
    char aData[0x30];
};

struct IError_141452850
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual const char* Describe(char* szBuffer);
};

Exception_141452850* sub_0000000141447E40(Exception_141452850* pException, const char* szMessage);   // 0x0000000141447E40
extern _ThrowInfo g_0000000141985870;   // 0x0000000141985870

// 0x0000000141452850
void sub_0000000141452850(IError_141452850* pError)
{
    // non-original: the source throws the exception built from the error's description; the project flags have no
    // /EH, so the throw is written out
    Exception_141452850 exception;
    char szBuffer[0x20];
    sub_0000000141447E40(&exception, pError->Describe(szBuffer));
    _CxxThrowException(&exception, &g_0000000141985870);
}
