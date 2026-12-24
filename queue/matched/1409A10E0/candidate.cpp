// Calls sub_00000001409A0A60 on the object, then clears the flag at +0x88.

struct Context_1409A0A60
{
    char unk0x00[0x88];
    bool bFlag;                     // +0x88
};

void sub_00000001409A0A60(Context_1409A0A60* pThis);   // 0x00000001409A0A60

// 0x00000001409A10E0
void sub_00000001409A10E0(Context_1409A0A60* pObject)
{
    sub_00000001409A0A60(pObject);
    pObject->bFlag = false;
}
