// Calls 0x1407CBA70 with a true flag by reference and by value, then passes the block at +0x11760 of the object
// 0x140E21140 returns on to 0x140F5AF90. Written from the disassembly.

struct sub_00000001407CAE20_Object;

void sub_00000001407CBA70(sub_00000001407CAE20_Object* pObject, const bool& bValue, bool bFlag);   // 0x00000001407CBA70
unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140F5AF90(unsigned char* pBlock);   // 0x0000000140F5AF90

// 0x00000001407CAE20
void sub_00000001407CAE20(sub_00000001407CAE20_Object* pObject)
{
    sub_00000001407CBA70(pObject, true, true);
    sub_0000000140F5AF90(sub_0000000140E21140() + 0x11760);
}
