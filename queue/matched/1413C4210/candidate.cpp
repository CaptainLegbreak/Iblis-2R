extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Exception_1413C4210
{
    char aData[0x30];
};

struct IError_1413C4210
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual const char* Describe(char* szBuffer);
};

Exception_1413C4210* sub_00000001413B9800(Exception_1413C4210* pException, const char* szMessage);   // 0x00000001413B9800
extern _ThrowInfo g_0000000141896F60;   // 0x0000000141896F60

// 0x00000001413C4210
void sub_00000001413C4210(IError_1413C4210* pError)
{
    // non-original: the source throws the exception built from the error's description; the project flags have no
    // /EH, so the throw is written out
    Exception_1413C4210 exception;
    char szBuffer[0x20];
    sub_00000001413B9800(&exception, pError->Describe(szBuffer));
    _CxxThrowException(&exception, &g_0000000141896F60);
}
