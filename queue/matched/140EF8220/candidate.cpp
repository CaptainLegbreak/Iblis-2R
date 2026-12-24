struct D2Object140EF8220Strc
{
    char pad0x00[0x250];
    char tMember[8];                    // 0x250
};

void sub_0000000140782400(void* pMember);   // 0x0000000140782400
struct Owner_140EF8340;
void sub_0000000140EF8340(Owner_140EF8340* pOwner);   // 0x0000000140EF8340

// 0x0000000140EF8220
bool sub_0000000140EF8220(D2Object140EF8220Strc* pObject)
{
    sub_0000000140782400(pObject->tMember);
    sub_0000000140EF8340((Owner_140EF8340*)pObject);
    return true;
}
