struct D2Object140F09F00Strc
{
    char pad0x00[0x140];
    char aMember[8];                    // 0x140
};

void sub_0000000140782400(void* pMember);   // 0x0000000140782400

// 0x0000000140F09F00
bool sub_0000000140F09F00(D2Object140F09F00Strc* pObject)
{
    sub_0000000140782400(pObject->aMember);
    return true;
}
