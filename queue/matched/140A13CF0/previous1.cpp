// Calls sub_0000000140A13670 on the object, then clears the flag at +0x88.

struct sub_0000000140A13CF0_Object
{
    char unk0x00[0x88];
    bool bFlag;                     // +0x88
};

void sub_0000000140A13670(sub_0000000140A13CF0_Object* pObject);   // 0x0000000140A13670

// 0x0000000140A13CF0
void sub_0000000140A13CF0(sub_0000000140A13CF0_Object* pObject)
{
    sub_0000000140A13670(pObject);
    pObject->bFlag = false;
}
