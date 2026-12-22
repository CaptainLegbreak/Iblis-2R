// fastlz1_decompress of FastLZ (Ariya Hidayat, MIT licence), built with FASTLZ_STRICT_ALIGN: copies go byte by byte.
typedef unsigned char flzuint8;
typedef unsigned int flzuint32;

// 0x00000001410E7170
int fastlz1_decompress(const void* input, int length, void* output, int maxout)
{
    const flzuint8* ip = (const flzuint8*)input;
    const flzuint8* ip_limit = ip + length;
    flzuint8* op = (flzuint8*)output;
    flzuint8* op_limit = op + maxout;
    flzuint32 ctrl = (*ip++) & 31;
    int loop = 1;

    do
    {
        const flzuint8* ref = op;
        flzuint32 len = ctrl >> 5;
        flzuint32 ofs = (ctrl & 31) << 8;

        if (ctrl >= 32)
        {
            len--;
            ref -= ofs;
            if (len == 7 - 1)
                len += *ip++;
            ref -= *ip++;

            if (op + len + 3 > op_limit)
                return 0;
            if (ref - 1 < (flzuint8*)output)
                return 0;

            if (ip < ip_limit)
                ctrl = *ip++;
            else
                loop = 0;

            if (ref == op)
            {
                // a run of one byte
                flzuint8 b = ref[-1];
                *op++ = b;
                *op++ = b;
                *op++ = b;
                for (; len; --len)
                    *op++ = b;
            }
            else
            {
                // copy from the reference
                ref--;
                *op++ = *ref++;
                *op++ = *ref++;
                *op++ = *ref++;
                for (; len; --len)
                    *op++ = *ref++;
            }
        }
        else
        {
            ctrl++;
            if (op + ctrl > op_limit)
                return 0;
            if (ip + ctrl > ip_limit)
                return 0;

            *op++ = *ip++;
            for (--ctrl; ctrl; ctrl--)
                *op++ = *ip++;

            loop = ip < ip_limit;
            if (loop)
                ctrl = *ip++;
        }
    } while (loop);

    return (int)(op - (flzuint8*)output);
}
