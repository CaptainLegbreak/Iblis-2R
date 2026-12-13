typedef unsigned long long u64;

// 0x0000000140E5CF40
void sub_0000000140E5CF40(const char* src, int srcStride, char* dst, int dstStride)
{
    *(u64*)dst = *(const u64*)src;
    src += srcStride; dst += dstStride;
    *(u64*)dst = *(const u64*)src;
    src += srcStride; dst += dstStride;
    *(u64*)dst = *(const u64*)src;
    src += srcStride; dst += dstStride;
    *(u64*)dst = *(const u64*)src;
}
