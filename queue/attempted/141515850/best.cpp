// 0x0000000141515850
int sub_0000000141515850(const unsigned short* src, const unsigned short* dst)
{
    int ret = 0;
    while (!(ret = (int)*src - (int)*dst) && *dst)
        ++src, ++dst;
    return ((-ret) < 0) - (ret < 0);
}
