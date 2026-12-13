class Handler_140DB3890
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual int Handle(void* pEvent);
};

struct Owner_140DB3890
{
    char pad_0000[0xC0];            // 0x00
    unsigned int nCount;            // 0xC0
    char pad_00C4[0x4];             // 0xC4
    Handler_140DB3890* apHandlers[1];    // 0xC8
};

// 0x0000000140DB3890
int sub_0000000140DB3890(Owner_140DB3890* pOwner, void* pEvent)
{
    for (unsigned int i = 0; i < pOwner->nCount; ++i)
    {
        int nResult = pOwner->apHandlers[i]->Handle(pEvent);
        if (nResult)
        {
            return nResult;
        }
    }
    return 0;
}
