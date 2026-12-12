// 0x000000014153FB60
bool sub_000000014153FB60(unsigned short vendorId, unsigned short productId)
{
    bool result = false;
    if (0x54C == vendorId && 0xBA0 == productId)
        result = true;
    return result;
}
