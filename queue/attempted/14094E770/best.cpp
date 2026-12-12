struct IFace
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(void* p2, void* p3, void* p4);
};

// 0x000000014094E770
void sub_000000014094E770(IFace* pThis, void* p2, void* p3, void* p4)
{
    pThis->V20(p2, p3, p4);
}
