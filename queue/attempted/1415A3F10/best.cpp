// 0x00000001415A3F10
int sub_00000001415A3F10(const unsigned short* src, const unsigned short* dst)
{
    int ret = 0;
    while (!(ret = (int)*src - (int)*dst) && *dst)
        ++src, ++dst;
    return ((-ret) < 0) - (ret < 0);
}
