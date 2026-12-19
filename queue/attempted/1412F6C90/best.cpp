// PCRE 8.3x JIT's do_utf_caselesscmp (pcre_jit_compile.c, BSD licence), 8-bit build with UTF and UCP: compares
// src1..end1 caselessly with the subject at args->uchar_ptr, character by character through the Unicode tables;
// returns where the subject match ends, 1 when the subject runs out, or null on a mismatch.

typedef unsigned char pcre_uchar;
typedef unsigned char pcre_uint8;
typedef unsigned short pcre_uint16;
typedef unsigned int pcre_uint32;
typedef int pcre_int32;

struct UcdRecord_1416D5900
{
    pcre_uint8 script;
    pcre_uint8 chartype;
    pcre_uint8 gbprop;
    pcre_uint8 caseset;
    pcre_int32 other_case;
};

extern const UcdRecord_1416D5900 g_00000001416D5900[];   // 0x00000001416D5900
extern const pcre_uint8 g_00000001416D6F80[];   // 0x00000001416D6F80
extern const pcre_uint16 g_00000001416D92C0[];   // 0x00000001416D92C0
extern const pcre_uint32 g_00000001416D9180[];   // 0x00000001416D9180

struct JitArguments_1412F6C90
{
    void* stack;                            // 0x00
    const pcre_uchar* str;                  // 0x08
    const pcre_uchar* begin;                // 0x10
    const pcre_uchar* end;                  // 0x18
    int* offsets;                           // 0x20
    pcre_uchar* uchar_ptr;                  // 0x28
};

#define UCD_BLOCK_SIZE 128
#define GET_UCD(ch) (g_00000001416D5900 + \
    g_00000001416D92C0[g_00000001416D6F80[(int)(ch) / UCD_BLOCK_SIZE] * \
    UCD_BLOCK_SIZE + (int)(ch) % UCD_BLOCK_SIZE])

#define GETUTF8INC(c, eptr) \
    { \
    if ((c & 0x20) == 0) \
      c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); \
    else if ((c & 0x10) == 0) \
      { \
      c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); \
      eptr += 2; \
      } \
    else if ((c & 0x08) == 0) \
      { \
      c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | \
          ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); \
      eptr += 3; \
      } \
    else if ((c & 0x04) == 0) \
      { \
      c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | \
          ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | \
          (eptr[3] & 0x3f); \
      eptr += 4; \
      } \
    else \
      { \
      c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | \
          ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | \
          ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); \
      eptr += 5; \
      } \
    }

#define GETCHARINC(c, eptr) \
  c = *eptr++; \
  if (c >= 0xc0) GETUTF8INC(c, eptr);

// 0x00000001412F6C90
const pcre_uchar* sub_00000001412F6C90(pcre_uchar* src1, JitArguments_1412F6C90* args, pcre_uchar* end1)
{
    pcre_uint32 c1, c2;
    const pcre_uchar* src2 = args->uchar_ptr;
    const pcre_uchar* end2 = args->end;
    const UcdRecord_1416D5900* ur;
    const pcre_uint32* pp;

    while (src1 < end1)
    {
        if (src2 >= end2)
            return (pcre_uchar*)1;
        GETCHARINC(c1, src1);
        GETCHARINC(c2, src2);
        ur = GET_UCD(c2);
        if (c1 != c2 && c1 != c2 + ur->other_case)
        {
            pp = g_00000001416D9180 + ur->caseset;
            for (;;)
            {
                if (c1 < *pp) return 0;
                if (c1 == *pp++) break;
            }
        }
    }
    return src2;
}
