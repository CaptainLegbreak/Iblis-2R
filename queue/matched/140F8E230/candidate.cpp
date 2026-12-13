struct D2Object140F8E230Strc
{
    char pad0x00[0x140];
    char aMember[8];                    // 0x140
};

void sub_00000001407F3520(void* pMember);   // 0x00000001407F3520

// 0x0000000140F8E230
bool sub_0000000140F8E230(D2Object140F8E230Strc* pObject)
{
    sub_00000001407F3520(pObject->aMember);
    return true;
}
