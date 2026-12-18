// Calls virtual +0x10 of the object the object's virtual +0x58 returns (tail call).

struct sub_0000000140B72F40_Inner
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
};

struct sub_0000000140B72F40_Object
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
    virtual sub_0000000140B72F40_Inner* vf58();
};

// 0x0000000140B72F40
void sub_0000000140B72F40(sub_0000000140B72F40_Object* pObject)
{
    pObject->vf58()->vf10();
}
