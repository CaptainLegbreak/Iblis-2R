// libtommath (28-bit digits): reads a little-endian byte string into a.
struct mp_int
{
    int used;
    int alloc;
    int sign;
    unsigned int* dp;
};

int sub_00000001414D2B40(mp_int* a, int size);   // 0x00000001414D2B40
// iblis: differs mp_grow; the same mp_int its verified source calls IntArray_1414D2B40
int sub_00000001414D3370(mp_int* a, int b, mp_int* c);   // 0x00000001414D3370
int sub_00000001414D2C90(mp_int* a, unsigned int b, mp_int* c);   // 0x00000001414D2C90

#define DIGIT_BIT 28

// Grows a to the digits the bytes need, clears it, then takes the bytes from the last one down: shift left by 8 and
// add the byte.
// 0x00000001414D03C0
void sub_00000001414D03C0(mp_int* a, const unsigned char* b, unsigned long long c)
{
    unsigned long long nDigits = (c * 8 + (DIGIT_BIT - 1)) / DIGIT_BIT;
    if (nDigits <= 0x7FFFFFFF)
        sub_00000001414D2B40(a, (int)nDigits);

    a->sign = 0;
    a->used = 0;
    unsigned int* pDigit = a->dp;
    for (int i = 0; i < a->alloc; ++i)
        *pDigit++ = 0;

    const unsigned char* pByte = b + c - 1;
    while (c--)
    {
        sub_00000001414D3370(a, 8, a);
        sub_00000001414D2C90(a, *pByte--, a);
    }
}
