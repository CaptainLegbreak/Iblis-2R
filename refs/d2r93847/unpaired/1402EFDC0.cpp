// Runs 0x14038F270 on the object, then returns its pointer at +0xA8.

struct sub_00000001402EFDC0_Object
{
    char _unk0x00[0xA8];
    void* pFieldA8;                                  // +0xA8
};

void sub_000000014038F270(sub_00000001402EFDC0_Object* pObject);   // 0x000000014038F270

// 0x00000001402EFDC0
void* sub_00000001402EFDC0(sub_00000001402EFDC0_Object* pObject)
{
    sub_000000014038F270(pObject);
    return pObject->pFieldA8;
}
