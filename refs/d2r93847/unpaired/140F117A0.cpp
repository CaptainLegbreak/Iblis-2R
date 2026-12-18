// Calls virtual +0x220 of the interface at +0x20 of the object the given one keeps at +0x8 (tail call).

struct sub_0000000140F117A0_Interface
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
};

struct sub_0000000140F117A0_Inner
{
    char _unk0x00[0x20];
    sub_0000000140F117A0_Interface tInterface;              // +0x20
};

struct sub_0000000140F117A0_Object
{
    char _unk0x00[0x8];
    sub_0000000140F117A0_Inner* pInner;                     // +0x8
};

// 0x0000000140F117A0
void sub_0000000140F117A0(sub_0000000140F117A0_Object* pObject)
{
    pObject->pInner->tInterface.vf220();
}
