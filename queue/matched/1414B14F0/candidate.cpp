// 0x00000001414B14F0
bool sub_00000001414B14F0(unsigned short vendorId, unsigned short productId)
{
    bool result = false;
    if (0x54C == vendorId && 0xCE6 == productId)
        result = true;
    return result;
}
