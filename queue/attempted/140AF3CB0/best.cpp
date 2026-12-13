class sub_0000000140AF3CB0_Cursor
{
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void vfunc30();
    virtual void vfunc38();
    virtual void vfunc40();
    virtual void vfunc48();
    virtual void vfunc50();
    virtual void StepBack();      // +0x58
    virtual void vfunc60();
    virtual void StepForward();   // +0x68
    virtual void Begin();         // +0x70

    void Move(int nSteps);
};

// 0x0000000140AF3CB0
void sub_0000000140AF3CB0_Cursor::Move(int nSteps)
{
    Begin();
    for (; nSteps > 0; --nSteps)
        StepForward();
    for (; nSteps < 0; ++nSteps)
        StepBack();
}
