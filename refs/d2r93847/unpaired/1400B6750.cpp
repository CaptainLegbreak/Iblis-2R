unsigned char* sub_00000001400B6F70();   // 0x00000001400B6F70
void sub_00000001400B78C0(unsigned char* pTarget, unsigned char* pSource);   // 0x00000001400B78C0

// 0x00000001400B6750
void sub_00000001400B6750()
{
    unsigned char* pObject = sub_00000001400B6F70();
    sub_00000001400B78C0(pObject + 0x840, pObject + 0x28);
}
