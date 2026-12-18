// Calls virtual +0x368 of the object kept at +0x20 with the second argument, and returns the second argument.

struct sub_0000000141088610_Target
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
    virtual void vf1A8();
    virtual void vf1B0();
    virtual void vf1B8();
    virtual void vf1C0();
    virtual void vf1C8();
    virtual void vf1D0();
    virtual void vf1D8();
    virtual void vf1E0();
    virtual void vf1E8();
    virtual void vf1F0();
    virtual void vf1F8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2A0();
    virtual void vf2A8();
    virtual void vf2B0();
    virtual void vf2B8();
    virtual void vf2C0();
    virtual void vf2C8();
    virtual void vf2D0();
    virtual void vf2D8();
    virtual void vf2E0();
    virtual void vf2E8();
    virtual void vf2F0();
    virtual void vf2F8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368(void* pValue);
};

struct sub_0000000141088610_Object
{
    char _unk0x00[0x20];
    sub_0000000141088610_Target* pTarget;            // +0x20
};

// 0x0000000141088610
void* sub_0000000141088610(sub_0000000141088610_Object* pObject, void* pValue)
{
    pObject->pTarget->vf368(pValue);
    return pValue;
}
