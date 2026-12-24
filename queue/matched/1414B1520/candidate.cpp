// 0x00000001414B1520
bool sub_00000001414B1520(unsigned short vendorId, unsigned short productId)
{
    bool result = false;
    if (0x54C == vendorId && 0xBA0 == productId)
        result = true;
    return result;
}
