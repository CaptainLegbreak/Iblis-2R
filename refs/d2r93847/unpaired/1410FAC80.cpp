// Runs 0x1410EAEA0 with both arguments and returns the second.

void sub_00000001410EAEA0(void* pArg0, void* pArg1);   // 0x00000001410EAEA0

// 0x00000001410FAC80
void* sub_00000001410FAC80(void* pArg0, void* pArg1)
{
    sub_00000001410EAEA0(pArg0, pArg1);
    return pArg1;
}
