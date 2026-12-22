// MD5Update (RSA reference implementation): adds the input to the bit count, fills the 64-byte block buffer,
// transforms each full block and keeps the rest in the buffer.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct MD5Context_140B27DC0
{
    unsigned int state[4];                  // 0x00
    unsigned int count[2];                  // 0x10
    unsigned char buffer[64];               // 0x18
};
void sub_0000000140B27FB0(unsigned int* pState, const unsigned char* pBlock);   // 0x0000000140B27FB0

// 0x0000000140B27DC0
void sub_0000000140B27DC0(MD5Context_140B27DC0* context, const unsigned char* input, unsigned int inputLen)
{
    unsigned int i, index, partLen;
    index = (context->count[0] >> 3) & 0x3F;
    if ((context->count[0] += (inputLen << 3)) < (inputLen << 3))
        context->count[1]++;
    context->count[1] += (inputLen >> 29);
    partLen = 64 - index;
    if (inputLen >= partLen)
    {
        memcpy(&context->buffer[index], input, partLen);
        sub_0000000140B27FB0(context->state, context->buffer);
        for (i = partLen; i + 63 < inputLen; i += 64)
            sub_0000000140B27FB0(context->state, &input[i]);
        index = 0;
    }
    else
        i = 0;
    memcpy(&context->buffer[index], &input[i], inputLen - i);
}
