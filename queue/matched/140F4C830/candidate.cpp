struct IInnerIface
{
    virtual void V00(); virtual void V01();
    virtual void V02();
};

struct IOuterIface
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual IInnerIface* V10();
};

// 0x0000000140F4C830
void sub_0000000140F4C830(IOuterIface* pThis)
{
    pThis->V10()->V02();
}
