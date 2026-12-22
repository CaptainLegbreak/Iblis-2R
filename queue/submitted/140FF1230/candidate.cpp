struct D2SourceStrc
{
    char pad0x000[0x100];
    double fValue; // 0x100
};

struct D2TargetStrc
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void SetValue(void* pArg, float fValue); // 0x18
};

// 0x0000000140FF1230
void sub_0000000140FF1230(D2TargetStrc* pTarget, void* pArg, void* pC, void* pD, D2SourceStrc** ppSource)
{
    float fValue = (float)(*ppSource)->fValue;
    // non-original: a lambda around the code; the original probably inlined a helper here
    [=]() -> void
    {
    pTarget->SetValue(pArg, fValue);
    }();
}
