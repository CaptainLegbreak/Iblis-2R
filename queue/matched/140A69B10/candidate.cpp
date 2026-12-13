void sub_0000000140A6EAF0(void* pThis, int nValue, void* pArg);   // 0x0000000140A6EAF0
struct sub_0000000140A69B10_Obj
{
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual int GetValue();
};

// 0x0000000140A69B10
void sub_0000000140A69B10(sub_0000000140A69B10_Obj* pThis, void* pArg)
{
    sub_0000000140A6EAF0(pThis, pThis->GetValue(), pArg);
}
