// 1 when the object's virtual +0xB0 reports false, else 0.

struct sub_0000000140B27EA0_Object
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual bool vfB0();
};

// 0x0000000140B27EA0
int sub_0000000140B27EA0(sub_0000000140B27EA0_Object* pObject)
{
    return !pObject->vfB0() ? 1 : 0;
}
