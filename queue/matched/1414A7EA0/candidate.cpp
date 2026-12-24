// 0x00000001414A7EA0: sets a comment string: the old one goes back through the shared handler, the text must be
// empty or start with '/', and the new one is a handler-made copy of the whole text.

extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Handler_1414A7F20
{
    virtual void Slot00();
    virtual void* Duplicate(void* pValue);                       // 0x08
    virtual void Slot02();
    virtual char* DuplicateText(const char* pText, int nLength); // 0x18
    virtual void Release(char* pText);                           // 0x20
};

Handler_1414A7F20** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs returns the address of the function-local static that holds the shared handler; the void() declaration came from a forwarder that ignores it

struct sub_0000000140A9F220_Error { void* vtbl; void* p8; void* p10; };
sub_0000000140A9F220_Error* sub_0000000140A9F220(sub_0000000140A9F220_Error* pError, const char* szMessage);   // 0x0000000140A9F220
extern _ThrowInfo g_0000000141897470;   // 0x0000000141897470

struct Comment_1414A7EA0
{
    char* pText;    // 0x00
};

// 0x00000001414A7EA0
void sub_00000001414A7EA0(Comment_1414A7EA0* pThis, const char* pText)
{
    if (pThis->pText)
        (*sub_00000001414A7E10())->Release(pThis->pText);
    if (pText[0] != '\0' && pText[0] != '/')
    {
        // non-original: the source is `throw Error("Comments must start with /");`; the project flags have no /EH, so the throw is written out
        sub_0000000140A9F220_Error tError;
        sub_0000000140A9F220(&tError, "Comments must start with /");
        _CxxThrowException(&tError, &g_0000000141897470);
    }
    pThis->pText = (*sub_00000001414A7E10())->DuplicateText(pText, -1);
}
