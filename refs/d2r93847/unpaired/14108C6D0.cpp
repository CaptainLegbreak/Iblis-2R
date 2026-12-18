// Calls virtual +0x1A8 of the object kept at +0x20 with the second argument, and returns the second argument.

struct sub_000000014108C6D0_Target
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
    virtual void vfB0();
    virtual void vfB8();
    virtual void vfC0();
    virtual void vfC8();
    virtual void vfD0();
    virtual void vfD8();
    virtual void vfE0();
    virtual void vfE8();
    virtual void vfF0();
    virtual void vfF8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1A0();
    virtual void vf1A8(void* pValue);
};

struct sub_000000014108C6D0_Object
{
    char _unk0x00[0x20];
    sub_000000014108C6D0_Target* pTarget;            // +0x20
};

// 0x000000014108C6D0
void* sub_000000014108C6D0(sub_000000014108C6D0_Object* pObject, void* pValue)
{
    pObject->pTarget->vf1A8(pValue);
    return pValue;
}
