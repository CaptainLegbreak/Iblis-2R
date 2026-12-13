int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct sub_0000000141508170_Object
{
    char unk0x00[0x291];    // +0x00
    unsigned char nActive;  // +0x291
};

// 0x0000000141508170
int sub_0000000141508170(sub_0000000141508170_Object* pObject)
{
    if (pObject->nActive && sub_00000001414DDBA0())
    {
        sub_00000001414DDBA0();
    }
    return pObject->nActive != 0;
}
