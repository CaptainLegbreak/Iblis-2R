// Sets the state byte at +0x14 to 3, then calls virtual +0x238 of the interface at +0x20 of the object kept at
// +0x08 (tail call).

struct sub_0000000140F11A60_Interface
{
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0A0();
    virtual void vf0A8();
    virtual void vf0B0();
    virtual void vf0B8();
    virtual void vf0C0();
    virtual void vf0C8();
    virtual void vf0D0();
    virtual void vf0D8();
    virtual void vf0E0();
    virtual void vf0E8();
    virtual void vf0F0();
    virtual void vf0F8();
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
};

struct sub_0000000140F11A60_Inner
{
    char _unk0x00[0x20];
    sub_0000000140F11A60_Interface tInterface;       // +0x20
};

struct sub_0000000140F11A60_Object
{
    char _unk0x00[0x08];
    sub_0000000140F11A60_Inner* pInner;              // +0x08
    char _unk0x10[0x04];
    unsigned char nState;                            // +0x14
};

// 0x0000000140F11A60
void sub_0000000140F11A60(sub_0000000140F11A60_Object* pObject)
{
    pObject->nState = 3;
    pObject->pInner->tInterface.vf238();
}
