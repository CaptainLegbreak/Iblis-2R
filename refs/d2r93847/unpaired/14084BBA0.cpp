// 0x000000014084BBA0  UI message release
// D2R-only (widget UI): post-dispatch, releases a message through the UI message pool (0x140846010, vtable +0x20).
// A member: the object in rcx is not used.

struct D2UIMessageStrc;

struct D2UIMessagePoolStrc
{
    virtual void Fn00();
    virtual void Fn08();
    virtual void Fn10();
    virtual void Fn18();
    virtual void Release(D2UIMessageStrc* pMessage);   // +0x20
};

D2UIMessagePoolStrc* sub_0000000140846010();   // 0x0000000140846010

// 0x000000014084BBA0
void sub_000000014084BBA0(void* pUnused, D2UIMessageStrc* pMessage)
{
    sub_0000000140846010()->Release(pMessage);
}
