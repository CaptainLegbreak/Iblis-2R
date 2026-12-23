// 0x00000001415364E0: sets a comment string: the old one goes back through the shared handler, the text must be
// empty or start with '/', and the new one is a handler-made copy of the whole text.

extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Handler_141536560
{
    virtual void Slot00();
    virtual void* Duplicate(void* pValue);                       // 0x08
    virtual void Slot02();
    virtual char* DuplicateText(const char* pText, int nLength); // 0x18
    virtual void Release(char* pText);                           // 0x20
};

Handler_141536560** sub_0000000141536450();   // 0x0000000141536450
// iblis: differs returns the address of the function-local static that holds the shared handler; the void() declaration came from a forwarder that ignores it

struct sub_0000000140B18FB0_Error { void* vtbl; void* p8; void* p10; };
sub_0000000140B18FB0_Error* sub_0000000140B18FB0(sub_0000000140B18FB0_Error* pError, const char* szMessage);   // 0x0000000140B18FB0
extern _ThrowInfo g_0000000141985DC0;   // 0x0000000141985DC0

struct Comment_1415364E0
{
    char* pText;    // 0x00
};

// 0x00000001415364E0
void sub_00000001415364E0(Comment_1415364E0* pThis, const char* pText)
{
    if (pThis->pText)
        (*sub_0000000141536450())->Release(pThis->pText);
    if (pText[0] != '\0' && pText[0] != '/')
    {
        // non-original: the source is `throw Error("Comments must start with /");`; the project flags have no /EH, so the throw is written out
        sub_0000000140B18FB0_Error tError;
        sub_0000000140B18FB0(&tError, "Comments must start with /");
        _CxxThrowException(&tError, &g_0000000141985DC0);
    }
    pThis->pText = (*sub_0000000141536450())->DuplicateText(pText, -1);
}
