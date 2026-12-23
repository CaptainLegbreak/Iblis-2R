struct D2Object140F7C550Strc
{
    char pad0x00[0x250];
    char tMember[8];                    // 0x250
};

void sub_00000001407F3520(void* pMember);   // 0x00000001407F3520
struct Owner_140F7C670;
void sub_0000000140F7C670(Owner_140F7C670* pOwner);   // 0x0000000140F7C670

// 0x0000000140F7C550
bool sub_0000000140F7C550(D2Object140F7C550Strc* pObject)
{
    sub_00000001407F3520(pObject->tMember);
    sub_0000000140F7C670((Owner_140F7C670*)pObject);
    return true;
}
