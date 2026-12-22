// MD5Final (RSA reference implementation): pads the message, appends the bit count, writes the digest
// and clears the context.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct MD5Context_140B27DC0
{
    unsigned int state[4];                  // 0x00
    unsigned int count[2];                  // 0x10
    unsigned char buffer[64];               // 0x18
};
void sub_0000000140B27DC0(MD5Context_140B27DC0* context, const unsigned char* input, unsigned int inputLen);   // 0x0000000140B27DC0
// MD5 padding: 0x80, then zeros.
extern unsigned char g_0000000141D1C600[64];   // 0x0000000141D1C600

static void Encode_140B27E90(unsigned char* output, const unsigned int* input, unsigned int len)
{
    unsigned int i, j;
    for (i = 0, j = 0; j < len; i++, j += 4)
    {
        output[j] = (unsigned char)(input[i] & 0xff);
        output[j + 1] = (unsigned char)((input[i] >> 8) & 0xff);
        output[j + 2] = (unsigned char)((input[i] >> 16) & 0xff);
        output[j + 3] = (unsigned char)((input[i] >> 24) & 0xff);
    }
}

// 0x0000000140B27E90
void sub_0000000140B27E90(unsigned char digest[16], MD5Context_140B27DC0* context)
{
    unsigned char bits[8];
    unsigned int index, padLen;
    Encode_140B27E90(bits, context->count, 8);
    index = (unsigned int)((context->count[0] >> 3) & 0x3f);
    padLen = (index < 56) ? (56 - index) : (120 - index);
    sub_0000000140B27DC0(context, g_0000000141D1C600, padLen);
    sub_0000000140B27DC0(context, bits, 8);
    Encode_140B27E90(digest, context->state, 16);
    memset(context, 0, sizeof(*context));
}
