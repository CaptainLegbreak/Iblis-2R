// Runs 0x1415AC7F0 on the object, sets its flag at +0x34 and returns 0.

struct sub_00000001415AF440_Object
{
    char _unk0x00[0x34];
    bool bFlag34;                                    // +0x34
};

void sub_00000001415AC7F0(sub_00000001415AF440_Object* pObject);   // 0x00000001415AC7F0

// 0x00000001415AF440
int sub_00000001415AF440(sub_00000001415AF440_Object* pObject)
{
    sub_00000001415AC7F0(pObject);
    pObject->bFlag34 = true;
    return 0;
}
