struct D2Object140F7C580Strc
{
    char pad0x00[0x280];
    char tMember[8];                    // 0x280
};

void sub_00000001407F3520(void* pMember);   // 0x00000001407F3520
void sub_00000001407EC940(void* pObject);   // 0x00000001407EC940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140F7C580
bool sub_0000000140F7C580(D2Object140F7C580Strc* pObject)
{
    sub_00000001407F3520(pObject->tMember);
    sub_00000001407EC940(pObject);
    return true;
}
