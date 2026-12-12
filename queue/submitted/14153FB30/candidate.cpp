// 0x000000014153FB30
bool sub_000000014153FB30(unsigned short vendorId, unsigned short productId)
{
    bool result = false;
    if (0x54C == vendorId && 0xCE6 == productId)
        result = true;
    return result;
}
