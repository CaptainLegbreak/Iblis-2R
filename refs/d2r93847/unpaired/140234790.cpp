// Runs 0x1402347B0 on the object, then clears its flag at +0x08.

struct sub_0000000140234790_Object
{
    char _unk0x00[0x08];
    bool bFlag;                                      // +0x08
};

void sub_00000001402347B0(sub_0000000140234790_Object* pObject);   // 0x00000001402347B0

// 0x0000000140234790
void sub_0000000140234790(sub_0000000140234790_Object* pObject)
{
    sub_00000001402347B0(pObject);
    pObject->bFlag = false;
}
