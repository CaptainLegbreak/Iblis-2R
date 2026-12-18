// Runs 0x1410EABA0 with both arguments and returns the second.

void sub_00000001410EABA0(void* pArg0, void* pArg1);   // 0x00000001410EABA0

// 0x00000001410FAC60
void* sub_00000001410FAC60(void* pArg0, void* pArg1)
{
    sub_00000001410EABA0(pArg0, pArg1);
    return pArg1;
}
