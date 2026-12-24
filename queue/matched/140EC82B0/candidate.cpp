struct D2Object140EC82B0Strc
{
    char pad0x00[0x98];
    char aMember[8];                    // 0x98
};

void sub_0000000140772970(void* pMember);   // 0x0000000140772970

// 0x0000000140EC82B0
bool sub_0000000140EC82B0(D2Object140EC82B0Strc* pObject)
{
    sub_0000000140772970(pObject->aMember);
    return true;
}
