void sub_00000001409F4DE0(void* pThis, int nValue, void* pArg);   // 0x00000001409F4DE0
struct sub_00000001409EFE00_Obj
{
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual int GetValue();
};

// 0x00000001409EFE00
void sub_00000001409EFE00(sub_00000001409EFE00_Obj* pThis, void* pArg)
{
    sub_00000001409F4DE0(pThis, pThis->GetValue(), pArg);
}
