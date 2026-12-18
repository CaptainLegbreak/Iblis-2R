// Runs 0x140A7CA50 unless the flag at +0x1E8 is set, and reports success.

struct sub_0000000140AB92D0_Object
{
    char _unk0x000[0x1E8];
    bool bFlag1E8;                                   // +0x1E8
};

void sub_0000000140A7CA50(sub_0000000140AB92D0_Object* pObject);   // 0x0000000140A7CA50

// 0x0000000140AB92D0
bool sub_0000000140AB92D0(sub_0000000140AB92D0_Object* pObject)
{
    if (!pObject->bFlag1E8)
    {
        sub_0000000140A7CA50(pObject);
    }
    return true;
}
