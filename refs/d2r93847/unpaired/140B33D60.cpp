// Runs 0x140A7CA50 when the flag at +0x150 is set, and reports success.

struct sub_0000000140B33D60_Object
{
    char _unk0x000[0x150];
    bool bFlag150;                                   // +0x150
};

void sub_0000000140A7CA50(sub_0000000140B33D60_Object* pObject);   // 0x0000000140A7CA50

// 0x0000000140B33D60
bool sub_0000000140B33D60(sub_0000000140B33D60_Object* pObject)
{
    if (pObject->bFlag150)
    {
        sub_0000000140A7CA50(pObject);
    }
    return true;
}
