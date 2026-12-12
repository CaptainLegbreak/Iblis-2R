struct D2Object140F4C5E0Strc
{
    char pad0x00[0x98];
    char aMember[8];                    // 0x98
};

void sub_00000001407E3A90(void* pMember);   // 0x00000001407E3A90

// 0x0000000140F4C5E0
bool sub_0000000140F4C5E0(D2Object140F4C5E0Strc* pObject)
{
    sub_00000001407E3A90(pObject->aMember);
    return true;
}
