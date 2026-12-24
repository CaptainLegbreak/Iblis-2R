// Invokes a stored pointer-to-member function on the stored object, passing the argument on.
class __multiple_inheritance Target1404AB920;

struct Call1404AB920
{
    void* pUnk0;                                  // +0x00
    void (Target1404AB920::*pfnMember)(void*);    // +0x08 (function, this-adjustment)
    void* pUnk18;                                 // +0x18
    Target1404AB920* pTarget;                     // +0x20
};

// 0x00000001404AB920
void sub_00000001404AB920(Call1404AB920* pCall, void* pArg)
{
    void (Target1404AB920::*pfnMember)(void*) = pCall->pfnMember;
    (pCall->pTarget->*pfnMember)(pArg);
}
