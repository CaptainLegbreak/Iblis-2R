// check_char_prop from the published source of PCRE 8.41 (pcre_compile.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Written by Philip Hazel. Copyright (c) 1997-2016 University of Cambridge. All rights reserved.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// iblis: lang:c


typedef unsigned char pcre_uint8;
typedef unsigned short pcre_uint16;
typedef unsigned int pcre_uint32;
typedef int pcre_int32;
enum {
  ucp_C,
  ucp_L,
  ucp_M,
  ucp_N,
  ucp_P,
  ucp_S,
  ucp_Z
};
enum {
  ucp_Cc,
  ucp_Cf,
  ucp_Cn,
  ucp_Co,
  ucp_Cs,
  ucp_Ll,
  ucp_Lm,
  ucp_Lo,
  ucp_Lt,
  ucp_Lu,
  ucp_Mc,
  ucp_Me,
  ucp_Mn,
  ucp_Nd,
  ucp_Nl,
  ucp_No,
  ucp_Pc,
  ucp_Pd,
  ucp_Pe,
  ucp_Pf,
  ucp_Pi,
  ucp_Po,
  ucp_Ps,
  ucp_Sc,
  ucp_Sk,
  ucp_Sm,
  ucp_So,
  ucp_Zl,
  ucp_Zp,
  ucp_Zs
};
#define HSPACE_MULTIBYTE_CASES \
  case 0x1680:    \
  case 0x180e:    \
  case 0x2000:    \
  case 0x2001:    \
  case 0x2002:    \
  case 0x2003:    \
  case 0x2004:    \
  case 0x2005:    \
  case 0x2006:    \
  case 0x2007:    \
  case 0x2008:    \
  case 0x2009:    \
  case 0x200A:    \
  case 0x202f:    \
  case 0x205f:    \
  case 0x3000
#define HSPACE_BYTE_CASES \
  case CHAR_HT: \
  case CHAR_SPACE: \
  case CHAR_NBSP
#define HSPACE_CASES \
  HSPACE_BYTE_CASES: \
  HSPACE_MULTIBYTE_CASES
#define VSPACE_MULTIBYTE_CASES \
  case 0x2028:      \
  case 0x2029
#define VSPACE_BYTE_CASES \
  case CHAR_LF: \
  case CHAR_VT: \
  case CHAR_FF: \
  case CHAR_CR: \
  case CHAR_NEL
#define VSPACE_CASES \
  VSPACE_BYTE_CASES: \
  VSPACE_MULTIBYTE_CASES
typedef int BOOL;
#define FALSE   0
#define CHAR_HT                     '\011'
#define CHAR_VT                     '\013'
#define CHAR_FF                     '\014'
#define CHAR_CR                     '\015'
#define CHAR_LF                     '\012'
#define CHAR_NEL                    ((unsigned char)'\x85')
#define CHAR_SPACE                  '\040'
#define CHAR_UNDERSCORE             '\137'
#define CHAR_NBSP                   ((unsigned char)'\xa0')
#define PT_LAMP       1
#define PT_GC         2
#define PT_PC         3
#define PT_SC         4
#define PT_ALNUM      5
#define PT_SPACE      6
#define PT_PXSPACE    7
#define PT_WORD       8
#define PT_CLIST      9
#define PRIV(name) _pcre_##name
typedef struct {
  pcre_uint8 script;
  pcre_uint8 chartype;
  pcre_uint8 gbprop;
  pcre_uint8 caseset;
  pcre_int32 other_case;
} ucd_record;
#define UCD_BLOCK_SIZE 128
#define REAL_GET_UCD(ch) (PRIV(ucd_records) + \
        PRIV(ucd_stage2)[PRIV(ucd_stage1)[(int)(ch) / UCD_BLOCK_SIZE] * \
        UCD_BLOCK_SIZE + (int)(ch) % UCD_BLOCK_SIZE])
#define GET_UCD(ch) REAL_GET_UCD(ch)

extern const pcre_uint32 _pcre_ucp_gentype[];   // 0x00000001416D4EB0
#define _pcre_ucd_records g_00000001416D5900
extern const ucd_record g_00000001416D5900[];   // 0x00000001416D5900
// iblis: differs this is PCRE's own type; the record names it its own way
#define _pcre_ucd_stage1 g_00000001416D6F80
extern const pcre_uint8 g_00000001416D6F80[];   // 0x00000001416D6F80
// iblis: differs this is PCRE's own type; the record names it its own way
extern const pcre_uint32 _pcre_ucd_caseless_sets[];   // 0x00000001416D9180
#define _pcre_ucd_stage2 g_00000001416D92C0
extern const pcre_uint16 g_00000001416D92C0[];   // 0x00000001416D92C0
// iblis: differs this is PCRE's own type; the record names it its own way

// 0x00000001412CDA90
BOOL check_char_prop(pcre_uint32 c, unsigned int ptype, unsigned int pdata, BOOL negated)
{
const pcre_uint32 *p;
const ucd_record *prop = GET_UCD(c);

switch(ptype)
  {
  case PT_LAMP:
  return (prop->chartype == ucp_Lu ||
          prop->chartype == ucp_Ll ||
          prop->chartype == ucp_Lt) == negated;

  case PT_GC:
  return (pdata == PRIV(ucp_gentype)[prop->chartype]) == negated;

  case PT_PC:
  return (pdata == prop->chartype) == negated;

  case PT_SC:
  return (pdata == prop->script) == negated;

  /* These are specials */

  case PT_ALNUM:
  return (PRIV(ucp_gentype)[prop->chartype] == ucp_L ||
          PRIV(ucp_gentype)[prop->chartype] == ucp_N) == negated;

  /* Perl space used to exclude VT, but from Perl 5.18 it is included, which
  means that Perl space and POSIX space are now identical. PCRE was changed
  at release 8.34. */

  case PT_SPACE:    /* Perl space */
  case PT_PXSPACE:  /* POSIX space */
  switch(c)
    {
    HSPACE_CASES:
    VSPACE_CASES:
    return negated;

    default:
    return (PRIV(ucp_gentype)[prop->chartype] == ucp_Z) == negated;
    }
  break;  /* Control never reaches here */

  case PT_WORD:
  return (PRIV(ucp_gentype)[prop->chartype] == ucp_L ||
          PRIV(ucp_gentype)[prop->chartype] == ucp_N ||
          c == CHAR_UNDERSCORE) == negated;

  case PT_CLIST:
  p = PRIV(ucd_caseless_sets) + prop->caseset;
  for (;;)
    {
    if (c < *p) return !negated;
    if (c == *p++) return negated;
    }
  break;  /* Control never reaches here */
  }

return FALSE;
}
