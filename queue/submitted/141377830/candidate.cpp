struct sub_0000000141377830_Inner
{
    char unk0x00[0x70];
    unsigned short wValue;          // +0x70
};

struct sub_0000000141377830_Object
{
    char unk0x00[0x8];
    sub_0000000141377830_Inner* pInner;   // +0x08
};

// 0x0000000141377830
void sub_0000000141377830(sub_0000000141377830_Object* pObject, unsigned short wValue)
{
    pObject->pInner->wValue = wValue;
}
