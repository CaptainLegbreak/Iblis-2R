// Bit 0 of what virtual +0x20 of the interface at +0x18 returns.

struct sub_00000001413C03F0_Interface
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual unsigned char vf20();
};

struct sub_00000001413C03F0_Object
{
    char _unk0x00[0x18];
    sub_00000001413C03F0_Interface tInterface;       // +0x18
};

// 0x00000001413C03F0
unsigned char sub_00000001413C03F0(sub_00000001413C03F0_Object* pObject)
{
    return pObject->tInterface.vf20() & 1;
}
