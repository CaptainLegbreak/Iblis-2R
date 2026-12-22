extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Returns the product of the two floats at +0x00 and +0x04.

struct sub_0000000140FC6800_Size
{
    float fWidth;  // +0x00
    float fHeight; // +0x04
};

// 0x0000000140FC6800
float sub_0000000140FC6800(const sub_0000000140FC6800_Size* pSize)
{
    const float fWidth = pSize->fWidth;
    _ReadWriteBarrier();   // non-original: keeps the stores around it apart
    const float fHeight = pSize->fHeight;
    return fHeight * fWidth;
}
