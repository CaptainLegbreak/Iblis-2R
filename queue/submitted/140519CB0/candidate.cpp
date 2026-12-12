// Invokes a stored pointer-to-member function on the stored object, passing the argument on.
class __multiple_inheritance Target140519CB0;

struct Call140519CB0
{
    void* pUnk0;                                  // +0x00
    void (Target140519CB0::*pfnMember)(void*);    // +0x08 (function, this-adjustment)
    void* pUnk18;                                 // +0x18
    Target140519CB0* pTarget;                     // +0x20
};

// 0x0000000140519CB0
void sub_0000000140519CB0(Call140519CB0* pCall, void* pArg)
{
    void (Target140519CB0::*pfnMember)(void*) = pCall->pfnMember;
    (pCall->pTarget->*pfnMember)(pArg);
}
