// Runs 0x140B2D870 unless the flag at +0x61 is set, and reports success.

struct sub_0000000140B2EA50_Object
{
    char _unk0x00[0x61];
    bool bFlag61;                                    // +0x61
};

void sub_0000000140B2D870(sub_0000000140B2EA50_Object* pObject);   // 0x0000000140B2D870

// 0x0000000140B2EA50
bool sub_0000000140B2EA50(sub_0000000140B2EA50_Object* pObject)
{
    if (!pObject->bFlag61)
    {
        sub_0000000140B2D870(pObject);
    }
    return true;
}
