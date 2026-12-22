// Converts UTF-16 to UTF-8 (surrogate pairs combined; a high surrogate not followed by a low one fails with 0), then
// zero-fills the rest of the output when the text fits. Returns the bytes written.
#include <string.h>

// 0x00000001407FC680
unsigned int sub_00000001407FC680(char* pOut, unsigned int nOutSize, const unsigned short* pIn, unsigned int nIn)
{
    char* p = pOut;
    for (unsigned int i = 0; i < nIn; ++i)
    {
        unsigned short w = pIn[i];
        unsigned int c = w;
        if ((unsigned short)(w & 0xFC00) == (unsigned short)0xD800)
        {
            ++i;
            unsigned short w2 = pIn[i];
            if ((unsigned short)(w2 & 0xFC00) != (unsigned short)0xDC00)
                return 0;
            c = ((w & 0x3FF) << 10) + 0x10000 + (w2 & 0x3FF);
        }

        if (c <= 0x7F)
        {
            *p++ = (char)c;
        }
        else if (c <= 0x7FF)
        {
            *p++ = (char)(0xC0 | ((c >> 6) & 0x1F));
            *p++ = (char)(0x80 | (c & 0x3F));
        }
        else if (c <= 0xFFFF)
        {
            *p++ = (char)(0xE0 | ((c >> 12) & 0x0F));
            *p++ = (char)(0x80 | ((c >> 6) & 0x3F));
            *p++ = (char)(0x80 | (c & 0x3F));
        }
        else
        {
            *p++ = (char)(0xF0 | (c >> 18));
            *p++ = (char)(0x80 | ((c >> 12) & 0x3F));
            *p++ = (char)(0x80 | ((c >> 6) & 0x3F));
            *p++ = (char)(0x80 | (c & 0x3F));
        }
    }

    unsigned int nWritten = (unsigned int)(p - pOut);
    if (nWritten <= nOutSize)
        memset(pOut + nWritten, 0, nOutSize - nWritten + 1);
    return nWritten;
}
