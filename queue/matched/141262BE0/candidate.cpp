// PCRE 8.3x's was_newline (pcre_newline.c, BSD licence), 8-bit build: reports whether the character before ptr is
// a newline for NLTYPE_ANY or NLTYPE_ANYCRLF and stores its length in bytes (CR LF counts as one newline of 2).

typedef const unsigned char* PCRE_PUCHAR;
typedef unsigned int pcre_uint32;
typedef int BOOL;

#define NLTYPE_ANYCRLF 2
#define CHAR_LF  '\n'
#define CHAR_VT  '\v'
#define CHAR_FF  '\f'
#define CHAR_CR  '\r'
#define CHAR_NEL 0x85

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

#define BACKCHAR(eptr) while((*eptr & 0xc0) == 0x80) eptr--

#define GETCHAR(c, eptr) \
  c = *eptr; \
  if (c >= 0xc0) GETUTF8(c, eptr);

// 0x0000000141262BE0
BOOL sub_0000000141262BE0(PCRE_PUCHAR ptr, int type, PCRE_PUCHAR startptr, int* lenptr, BOOL utf)
{
    pcre_uint32 c;
    (void)utf;
    ptr--;
    if (utf)
    {
        BACKCHAR(ptr);
        GETCHAR(c, ptr);
    }
    else
        c = *ptr;

    if (type == NLTYPE_ANYCRLF) switch (c)
    {
    case CHAR_LF:
        *lenptr = (ptr > startptr && ptr[-1] == CHAR_CR) ? 2 : 1;
        return 1;

    case CHAR_CR: *lenptr = 1; return 1;
    default: return 0;
    }

    else switch (c)
    {
    case CHAR_LF:
        *lenptr = (ptr > startptr && ptr[-1] == CHAR_CR) ? 2 : 1;
        return 1;

    case CHAR_VT:
    case CHAR_FF:
    case CHAR_CR: *lenptr = 1; return 1;

    case CHAR_NEL: *lenptr = utf ? 2 : 1; return 1;
    case 0x2028:
    case 0x2029: *lenptr = 3; return 1;

    default: return 0;
    }
}
