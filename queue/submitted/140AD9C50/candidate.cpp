// ICU ustrcase.cpp: appendResult. Appends a case-mapping result (a code point, the original code point when
// negative, or a string of up to 0x1F units) to a UTF-16 buffer, or only counts its length when it does not fit.
typedef unsigned short UChar;
typedef int UChar32;
typedef signed char UBool;

#define UCASE_MAX_STRING_LENGTH 0x1f
#define U16_LENGTH(c) ((unsigned int)(c) <= 0xffff ? 1 : 2)
#define U16_APPEND(s, i, capacity, c, isError) { \
    if((unsigned int)(c)<=0xffff) { \
        (s)[(i)++]=(unsigned short)(c); \
    } else if((unsigned int)(c)<=0x10ffff && (i)+1<(capacity)) { \
        (s)[(i)++]=(unsigned short)(((c)>>10)+0xd7c0); \
        (s)[(i)++]=(unsigned short)(((c)&0x3ff)|0xdc00); \
    } else /* c>0x10ffff or not enough space */ { \
        (isError)=1; \
    } \
}

// 0x0000000140AD9C50
int sub_0000000140AD9C50(UChar* dest, int destIndex, int destCapacity, int result, const UChar* s)
{
    UChar32 c;
    int length;

    /* decode the result */
    if (result < 0) {
        /* (not) original code point */
        c = ~result;
        length = U16_LENGTH(c);
    } else if (result <= UCASE_MAX_STRING_LENGTH) {
        c = -1;
        length = result;
    } else {
        c = result;
        length = U16_LENGTH(c);
    }
    if (length > (0x7fffffff - destIndex)) {
        return -1;  // integer overflow
    }

    if (destIndex < destCapacity) {
        /* append the result */
        if (c >= 0) {
            /* code point */
            UBool isError = 0;
            U16_APPEND(dest, destIndex, destCapacity, c, isError);
            if (isError) {
                /* overflow, nothing written */
                destIndex += length;
            }
        } else {
            /* string */
            if ((destIndex + length) <= destCapacity) {
                while (length > 0) {
                    dest[destIndex++] = *s++;
                    --length;
                }
            } else {
                /* overflow */
                destIndex += length;
            }
        }
    } else {
        /* preflight */
        destIndex += length;
    }
    return destIndex;
}
