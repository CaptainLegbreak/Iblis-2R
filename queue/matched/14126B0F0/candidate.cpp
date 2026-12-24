// PCRE 8.3x JIT's char_has_othercase (pcre_jit_compile.c, BSD licence), 8-bit build with UTF and UCP: reads the
// character at cc (decoding UTF-8 when the pattern is UTF) and reports whether it has another case, through the
// Unicode tables above 127 and the flip-case table below.

typedef unsigned char pcre_uchar;
typedef unsigned char pcre_uint8;
typedef unsigned short pcre_uint16;
typedef int pcre_int32;
typedef int BOOL;

struct UcdRecord_1415EDA00
{
    pcre_uint8 script;
    pcre_uint8 chartype;
    pcre_uint8 gbprop;
    pcre_uint8 caseset;
    pcre_int32 other_case;
};

extern const UcdRecord_1415EDA00 g_00000001415EDA00[];   // 0x00000001415EDA00
extern const pcre_uint8 g_00000001415EF080[];   // 0x00000001415EF080
extern const pcre_uint16 g_00000001415F13C0[];   // 0x00000001415F13C0

struct Common_14126B0F0
{
    char pad00[0x78];
    const pcre_uint8* fcc;                  // 0x78
    char pad80[0x1ac - 0x80];
    BOOL utf;                               // 0x1ac
};

#define UCD_BLOCK_SIZE 128
#define GET_UCD(ch) (g_00000001415EDA00 + \
    g_00000001415F13C0[(int)g_00000001415EF080[(int)(ch) / UCD_BLOCK_SIZE] * \
    UCD_BLOCK_SIZE + (int)(ch) % UCD_BLOCK_SIZE])
#define UCD_OTHERCASE(ch) ((unsigned int)((int)ch + (int)(GET_UCD(ch)->other_case)))

#define GETUTF8(c, eptr) \
    { \
    if ((c & 0x20) == 0) \
      c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); \
    else if ((c & 0x10) == 0) \
      c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); \
    else if ((c & 0x08) == 0) \
      c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | \
      ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); \
    else if ((c & 0x04) == 0) \
      c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | \
          ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | \
          (eptr[4] & 0x3f); \
    else \
      c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | \
          ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | \
          ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); \
    }

#define GETCHAR(c, eptr) \
  c = *eptr; \
  if (c >= 0xc0) GETUTF8(c, eptr);

// 0x000000014126B0F0
BOOL sub_000000014126B0F0(Common_14126B0F0* common, pcre_uchar* cc)
{
    unsigned int c;

    if (common->utf) {
        GETCHAR(c, cc);
        if (c > 127) {
            return c != UCD_OTHERCASE(c);
        }
    }
    else
        c = *cc;
    return common->fcc[c] != c;
}
