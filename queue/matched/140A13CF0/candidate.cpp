// Calls sub_0000000140A13670 on the object, then clears the flag at +0x88.

struct Context_140A13670
{
    char unk0x00[0x88];
    bool bFlag;                     // +0x88
};

void sub_0000000140A13670(Context_140A13670* pThis);   // 0x0000000140A13670

// 0x0000000140A13CF0
void sub_0000000140A13CF0(Context_140A13670* pObject)
{
    sub_0000000140A13670(pObject);
    pObject->bFlag = false;
}
