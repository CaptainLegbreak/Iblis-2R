void sub_0000000141293DF0(void* pMember);   // 0x0000000141293DF0

struct sub_0000000141295370_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

// 0x0000000141295370
void sub_0000000141295370(sub_0000000141295370_Object* pObject)
{
    sub_0000000141293DF0(pObject->aMember);
}
