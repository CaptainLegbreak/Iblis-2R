struct sub_000000014008A180_Inner
{
    char unk0x00[0x18];
    bool bFlag;                     // +0x18
};

struct sub_000000014008A180_Object
{
    char unk0x00[0x8];
    sub_000000014008A180_Inner* pInner;   // +0x08
};

// 0x000000014008A180
void sub_000000014008A180(sub_000000014008A180_Object* pObject)
{
    pObject->pInner->bFlag = true;
}
