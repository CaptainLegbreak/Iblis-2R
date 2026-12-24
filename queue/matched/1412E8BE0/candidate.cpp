struct sub_00000001412E8BE0_Inner
{
    char unk0x00[0x70];
    unsigned short wValue;          // +0x70
};

struct sub_00000001412E8BE0_Object
{
    char unk0x00[0x8];
    sub_00000001412E8BE0_Inner* pInner;   // +0x08
};

// 0x00000001412E8BE0
void sub_00000001412E8BE0(sub_00000001412E8BE0_Object* pObject, unsigned short wValue)
{
    pObject->pInner->wValue = wValue;
}
