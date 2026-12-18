// Runs 0x1402A98A0 on the object, then clears its flag at +0x632.

struct sub_00000001402C62E0_Object
{
    char _unk0x000[0x632];
    bool bFlag632;                                   // +0x632
};

void sub_00000001402A98A0(sub_00000001402C62E0_Object* pObject);   // 0x00000001402A98A0

// 0x00000001402C62E0
void sub_00000001402C62E0(sub_00000001402C62E0_Object* pObject)
{
    sub_00000001402A98A0(pObject);
    pObject->bFlag632 = false;
}
