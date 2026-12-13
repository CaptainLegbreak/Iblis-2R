extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

struct D2UnknownIface
{
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03();
};

struct D2UnknownStrc
{
    char unk0x000000[0x508040];
    D2UnknownIface tInner;                  // 0x508040
    char unk0x508048[0x50819C - 0x508048];
    long volatile nState;                   // 0x50819C
};

// 0x0000000140C38AA0
void sub_0000000140C38AA0(D2UnknownStrc* pThis)
{
    _InterlockedExchange(&pThis->nState, 2);
    pThis->tInner.V03();
}
