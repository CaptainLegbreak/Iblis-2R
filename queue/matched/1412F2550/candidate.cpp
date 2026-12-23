// scan_prefix from the published source of PCRE 8.41 (pcre_ord2utf8.c, pcre_jit_compile.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Written by Philip Hazel. Copyright (c) 1997-2012 University of Cambridge. All rights reserved.
// Written by Philip Hazel. Copyright (c) 1997-2013 University of Cambridge. All rights reserved.
// The machine code generator part (this module) was written by Zoltan Herczeg. Copyright (c) 2010-2013.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// iblis: lang:c


#define LINK_SIZE 2
typedef unsigned char pcre_uint8;
typedef unsigned short pcre_uint16;
typedef unsigned int pcre_uint32;
typedef int pcre_int32;
typedef unsigned char pcre_uchar;
#define MAX_255(c) 1
#define TABLE_GET(c, table, default) ((table)[c])
#define GET(a,n) \
  (((a)[n] << 8) | (a)[(n)+1])
#define IMM2_SIZE 2
#define GET2(a,n) \
  (unsigned int)(((a)[n] << 8) | (a)[(n)+1])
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
#define HAS_EXTRALEN(c) ((c) >= 0xc0)
#define GET_EXTRALEN(c) (PRIV(utf8_table4)[(c) & 0x3f])
#define GETCHAR(c, eptr) \
  c = *eptr; \
  if (c >= 0xc0) GETUTF8(c, eptr);
typedef int BOOL;
#define FALSE   0
#define TRUE    1
enum {
  OP_END,
  OP_SOD,
  OP_SOM,
  OP_SET_SOM,
  OP_NOT_WORD_BOUNDARY,
  OP_WORD_BOUNDARY,
  OP_NOT_DIGIT,
  OP_DIGIT,
  OP_NOT_WHITESPACE,
  OP_WHITESPACE,
  OP_NOT_WORDCHAR,
  OP_WORDCHAR,
  OP_ANY,
  OP_ALLANY,
  OP_ANYBYTE,
  OP_NOTPROP,
  OP_PROP,
  OP_ANYNL,
  OP_NOT_HSPACE,
  OP_HSPACE,
  OP_NOT_VSPACE,
  OP_VSPACE,
  OP_EXTUNI,
  OP_EODN,
  OP_EOD,
  OP_DOLL,
  OP_DOLLM,
  OP_CIRC,
  OP_CIRCM,
  OP_CHAR,
  OP_CHARI,
  OP_NOT,
  OP_NOTI,
  OP_STAR,
  OP_MINSTAR,
  OP_PLUS,
  OP_MINPLUS,
  OP_QUERY,
  OP_MINQUERY,
  OP_UPTO,
  OP_MINUPTO,
  OP_EXACT,
  OP_POSSTAR,
  OP_POSPLUS,
  OP_POSQUERY,
  OP_POSUPTO,
  OP_STARI,
  OP_MINSTARI,
  OP_PLUSI,
  OP_MINPLUSI,
  OP_QUERYI,
  OP_MINQUERYI,
  OP_UPTOI,
  OP_MINUPTOI,
  OP_EXACTI,
  OP_POSSTARI,
  OP_POSPLUSI,
  OP_POSQUERYI,
  OP_POSUPTOI,
  OP_NOTSTAR,
  OP_NOTMINSTAR,
  OP_NOTPLUS,
  OP_NOTMINPLUS,
  OP_NOTQUERY,
  OP_NOTMINQUERY,
  OP_NOTUPTO,
  OP_NOTMINUPTO,
  OP_NOTEXACT,
  OP_NOTPOSSTAR,
  OP_NOTPOSPLUS,
  OP_NOTPOSQUERY,
  OP_NOTPOSUPTO,
  OP_NOTSTARI,
  OP_NOTMINSTARI,
  OP_NOTPLUSI,
  OP_NOTMINPLUSI,
  OP_NOTQUERYI,
  OP_NOTMINQUERYI,
  OP_NOTUPTOI,
  OP_NOTMINUPTOI,
  OP_NOTEXACTI,
  OP_NOTPOSSTARI,
  OP_NOTPOSPLUSI,
  OP_NOTPOSQUERYI,
  OP_NOTPOSUPTOI,
  OP_TYPESTAR,
  OP_TYPEMINSTAR,
  OP_TYPEPLUS,
  OP_TYPEMINPLUS,
  OP_TYPEQUERY,
  OP_TYPEMINQUERY,
  OP_TYPEUPTO,
  OP_TYPEMINUPTO,
  OP_TYPEEXACT,
  OP_TYPEPOSSTAR,
  OP_TYPEPOSPLUS,
  OP_TYPEPOSQUERY,
  OP_TYPEPOSUPTO,
  OP_CRSTAR,
  OP_CRMINSTAR,
  OP_CRPLUS,
  OP_CRMINPLUS,
  OP_CRQUERY,
  OP_CRMINQUERY,
  OP_CRRANGE,
  OP_CRMINRANGE,
  OP_CRPOSSTAR,
  OP_CRPOSPLUS,
  OP_CRPOSQUERY,
  OP_CRPOSRANGE,
  OP_CLASS,
  OP_NCLASS,
  OP_XCLASS,
  OP_REF,
  OP_REFI,
  OP_DNREF,
  OP_DNREFI,
  OP_RECURSE,
  OP_CALLOUT,
  OP_ALT,
  OP_KET,
  OP_KETRMAX,
  OP_KETRMIN,
  OP_KETRPOS,
  OP_REVERSE,
  OP_ASSERT,
  OP_ASSERT_NOT,
  OP_ASSERTBACK,
  OP_ASSERTBACK_NOT,
  OP_ONCE,
  OP_ONCE_NC,
  OP_BRA,
  OP_BRAPOS,
  OP_CBRA,
  OP_CBRAPOS,
  OP_COND,
  OP_SBRA,
  OP_SBRAPOS,
  OP_SCBRA,
  OP_SCBRAPOS,
  OP_SCOND,
  OP_CREF,
  OP_DNCREF,
  OP_RREF,
  OP_DNRREF,
  OP_DEF,
  OP_BRAZERO,
  OP_BRAMINZERO,
  OP_BRAPOSZERO,
  OP_MARK,
  OP_PRUNE,
  OP_PRUNE_ARG,
  OP_SKIP,
  OP_SKIP_ARG,
  OP_THEN,
  OP_THEN_ARG,
  OP_COMMIT,
  OP_FAIL,
  OP_ACCEPT,
  OP_ASSERT_ACCEPT,
  OP_CLOSE,
  OP_SKIPZERO,
  OP_TABLE_LENGTH
};
#define cbit_space     0
#define cbit_digit    64
#define cbit_word    160
#define cbit_length  320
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
#define UCD_OTHERCASE(ch)   ((pcre_uint32)((int)ch + (int)(GET_UCD(ch)->other_case)))
#define SLJIT_INLINE __inline
typedef unsigned char sljit_u8;
typedef unsigned int sljit_u32;
typedef signed int sljit_s32;
typedef unsigned __int64 sljit_uw;
typedef __int64 sljit_sw;
#define SLJIT_ASSERT(x) \
	do { } while (0)
struct sljit_memory_fragment {
	struct sljit_memory_fragment *next;
	sljit_uw used_size;
	sljit_u8 memory[1];
};
struct sljit_label {
	struct sljit_label *next;
	sljit_uw addr;
	sljit_uw size;
};
struct sljit_jump {
	struct sljit_jump *next;
	sljit_uw addr;
	sljit_sw flags;
	union {
		sljit_uw target;
		struct sljit_label* label;
	} u;
};
struct sljit_const {
	struct sljit_const *next;
	sljit_uw addr;
};
struct sljit_compiler {
	sljit_s32 error;
	sljit_s32 options;
	struct sljit_label *labels;
	struct sljit_jump *jumps;
	struct sljit_const *consts;
	struct sljit_label *last_label;
	struct sljit_jump *last_jump;
	struct sljit_const *last_const;
	void *allocator_data;
	struct sljit_memory_fragment *buf;
	struct sljit_memory_fragment *abuf;
	sljit_s32 scratches;
	sljit_s32 saveds;
	sljit_s32 fscratches;
	sljit_s32 fsaveds;
	sljit_s32 local_size;
	sljit_uw size;
	sljit_uw executable_offset;
	sljit_uw executable_size;
	sljit_s32 mode32;
	sljit_s32 locals_offset;
};
typedef struct jump_list {
  struct sljit_jump *jump;
  struct jump_list *next;
} jump_list;
typedef struct stub_list {
  struct sljit_jump *start;
  struct sljit_label *quit;
  struct stub_list *next;
} stub_list;
typedef struct label_addr_list {
  struct sljit_label *label;
  sljit_uw *update_addr;
  struct label_addr_list *next;
} label_addr_list;
typedef struct backtrack_common {
  struct backtrack_common *prev;
  jump_list *nextbacktracks;
  struct backtrack_common *top;
  jump_list *topbacktracks;
  pcre_uchar *cc;
} backtrack_common;
typedef struct recurse_entry {
  struct recurse_entry *next;
  struct sljit_label *entry;
  jump_list *calls;
  sljit_sw start;
} recurse_entry;
typedef struct then_trap_backtrack {
  backtrack_common common;
  struct then_trap_backtrack *then_trap;
  sljit_sw start;
  jump_list *quit;
  int framesize;
} then_trap_backtrack;
typedef struct compiler_common {
  struct sljit_compiler *compiler;
  pcre_uchar *start;
  sljit_s32 *private_data_ptrs;
  void *read_only_data_head;
  sljit_u8 *optimized_cbracket;
  sljit_u8 *then_offsets;
  then_trap_backtrack *then_trap;
  sljit_s32 cbra_ptr;
  sljit_s32 ovector_start;
  sljit_s32 start_ptr;
  sljit_s32 req_char_ptr;
  sljit_s32 recursive_head_ptr;
  sljit_s32 start_used_ptr;
  sljit_s32 hit_start;
  sljit_s32 match_end_ptr;
  sljit_s32 mark_ptr;
  sljit_s32 control_head_ptr;
  sljit_s32 capture_last_ptr;
  pcre_uchar *fast_forward_bc_ptr;
  sljit_s32 fast_fail_start_ptr;
  sljit_s32 fast_fail_end_ptr;
  const sljit_u8 *fcc;
  sljit_sw lcc;
  int mode;
  BOOL might_be_empty;
  BOOL has_set_som;
  BOOL has_skip_arg;
  BOOL has_then;
  BOOL has_skip_in_assert_back;
  BOOL local_exit;
  BOOL positive_assert;
  int nltype;
  sljit_u32 nlmax;
  sljit_u32 nlmin;
  int newline;
  int bsr_nltype;
  sljit_u32 bsr_nlmax;
  sljit_u32 bsr_nlmin;
  int endonly;
  sljit_sw ctypes;
  pcre_uchar *name_table;
  sljit_sw name_count;
  sljit_sw name_entry_size;
  struct sljit_label *partialmatchlabel;
  struct sljit_label *quit_label;
  struct sljit_label *forced_quit_label;
  struct sljit_label *accept_label;
  struct sljit_label *ff_newline_shortcut;
  stub_list *stubs;
  label_addr_list *label_addrs;
  recurse_entry *entries;
  recurse_entry *currententry;
  jump_list *partialmatch;
  jump_list *quit;
  jump_list *positive_assert_quit;
  jump_list *forced_quit;
  jump_list *accept;
  jump_list *calllimit;
  jump_list *stackalloc;
  jump_list *revertframes;
  jump_list *wordboundary;
  jump_list *anynewline;
  jump_list *hspace;
  jump_list *vspace;
  jump_list *casefulcmp;
  jump_list *caselesscmp;
  jump_list *reset_match;
  BOOL jscript_compat;
  BOOL utf;
  BOOL use_ucp;
  jump_list *getucd;
  jump_list *utfreadchar;
  jump_list *utfreadchar16;
  jump_list *utfreadtype8;
} compiler_common;

#define _pcre_utf8_table1_size 6   // a const of pcre_tables.c, which the link folded
extern const int _pcre_utf8_table1[6];   // 0x00000001416D4F28
#define _pcre_utf8_table4 g_00000001416D4F40
extern const pcre_uint8 g_00000001416D4F40[64];   // 0x00000001416D4F40
// iblis: differs this is PCRE's own type; the record names it its own way
extern const int _pcre_utf8_table2[6];   // 0x00000001416D5028
#define _pcre_ucd_records g_00000001416D5900
extern const ucd_record g_00000001416D5900[720];   // 0x00000001416D5900
// iblis: differs this is PCRE's own type; the record names it its own way
#define _pcre_ucd_stage1 g_00000001416D6F80
extern const pcre_uint8 g_00000001416D6F80[8704];   // 0x00000001416D6F80
// iblis: differs this is PCRE's own type; the record names it its own way
#define _pcre_ucd_stage2 g_00000001416D92C0
extern const pcre_uint16 g_00000001416D92C0[29056];   // 0x00000001416D92C0
// iblis: differs this is PCRE's own type; the record names it its own way

static unsigned int _pcre_ord2utf(pcre_uint32 cvalue, pcre_uchar *buffer)
{

register int i, j;

for (i = 0; i < PRIV(utf8_table1_size); i++)
  if ((int)cvalue <= PRIV(utf8_table1)[i]) break;
buffer += i;
for (j = i; j > 0; j--)
 {
 *buffer-- = 0x80 | (cvalue & 0x3f);
 cvalue >>= 6;
 }
*buffer = PRIV(utf8_table2)[i] | cvalue;
return i + 1;

}

static pcre_uchar *bracketend(pcre_uchar *cc)
{
SLJIT_ASSERT((*cc >= OP_ASSERT && *cc <= OP_ASSERTBACK_NOT) || (*cc >= OP_ONCE && *cc <= OP_SCOND));
do cc += GET(cc, 1); while (*cc == OP_ALT);
SLJIT_ASSERT(*cc >= OP_KET && *cc <= OP_KETRPOS);
cc += 1 + LINK_SIZE;
return cc;
}

// 0x00000001412EFA90
static __declspec(noinline) BOOL char_has_othercase(compiler_common *common, pcre_uchar *cc)
{
/* Detects if the character has an othercase. */
unsigned int c;

if (common->utf)
  {
  GETCHAR(c, cc);
  if (c > 127)
    {
    return c != UCD_OTHERCASE(c);
    }
  }
else
  c = *cc;
return MAX_255(c) ? common->fcc[c] != c : FALSE;
}

static __forceinline unsigned int char_othercase(compiler_common *common, unsigned int c)
{
/* Returns with the othercase. */
if (common->utf && c > 127)
  {
  return UCD_OTHERCASE(c);
  }
return TABLE_GET(c, common->fcc, c);
}

static BOOL is_char7_bitset(const sljit_u8 *bitset, BOOL nclass)
{
/* Tells whether the character codes below 128 are enough
to determine a match. */
const sljit_u8 value = nclass ? 0xff : 0;
const sljit_u8 *end = bitset + 32;

bitset += 16;
do
  {
  if (*bitset++ != value)
    return FALSE;
  }
while (bitset < end);
return TRUE;
}

#define MAX_DIFF_CHARS 6

static __forceinline void add_prefix_char(pcre_uchar chr, pcre_uchar *chars)
{
pcre_uchar i, len;

len = chars[0];
if (len == 255)
  return;

if (len == 0)
  {
  chars[0] = 1;
  chars[1] = chr;
  return;
  }

for (i = len; i > 0; i--)
  if (chars[i] == chr)
    return;

if (len >= MAX_DIFF_CHARS - 1)
  {
  chars[0] = 255;
  return;
  }

len++;
chars[len] = chr;
chars[0] = len;
}

// 0x00000001412F2550
int scan_prefix(compiler_common *common, pcre_uchar *cc, pcre_uchar *chars, int max_chars, sljit_u32 *rec_count)
{
/* Recursive function, which scans prefix literals. */
BOOL last, any, class, caseless;
int len, repeat, len_save, consumed = 0;
sljit_u32 chr; /* Any unicode character. */
sljit_u8 *bytes, *bytes_end, byte;
pcre_uchar *alternative, *cc_save, *oc;
pcre_uchar othercase[8];

repeat = 1;
while (TRUE)
  {
  if (*rec_count == 0)
    return 0;
  (*rec_count)--;

  last = TRUE;
  any = FALSE;
  class = FALSE;
  caseless = FALSE;

  switch (*cc)
    {
    case OP_CHARI:
    caseless = TRUE;
    case OP_CHAR:
    last = FALSE;
    cc++;
    break;

    case OP_SOD:
    case OP_SOM:
    case OP_SET_SOM:
    case OP_NOT_WORD_BOUNDARY:
    case OP_WORD_BOUNDARY:
    case OP_EODN:
    case OP_EOD:
    case OP_CIRC:
    case OP_CIRCM:
    case OP_DOLL:
    case OP_DOLLM:
    /* Zero width assertions. */
    cc++;
    continue;

    case OP_ASSERT:
    case OP_ASSERT_NOT:
    case OP_ASSERTBACK:
    case OP_ASSERTBACK_NOT:
    cc = bracketend(cc);
    continue;

    case OP_PLUSI:
    case OP_MINPLUSI:
    case OP_POSPLUSI:
    caseless = TRUE;
    case OP_PLUS:
    case OP_MINPLUS:
    case OP_POSPLUS:
    cc++;
    break;

    case OP_EXACTI:
    caseless = TRUE;
    case OP_EXACT:
    repeat = GET2(cc, 1);
    last = FALSE;
    cc += 1 + IMM2_SIZE;
    break;

    case OP_QUERYI:
    case OP_MINQUERYI:
    case OP_POSQUERYI:
    caseless = TRUE;
    case OP_QUERY:
    case OP_MINQUERY:
    case OP_POSQUERY:
    len = 1;
    cc++;
    if (common->utf && HAS_EXTRALEN(*cc)) len += GET_EXTRALEN(*cc);
    max_chars = scan_prefix(common, cc + len, chars, max_chars, rec_count);
    if (max_chars == 0)
      return consumed;
    last = FALSE;
    break;

    case OP_KET:
    cc += 1 + LINK_SIZE;
    continue;

    case OP_ALT:
    cc += GET(cc, 1);
    continue;

    case OP_ONCE:
    case OP_ONCE_NC:
    case OP_BRA:
    case OP_BRAPOS:
    case OP_CBRA:
    case OP_CBRAPOS:
    alternative = cc + GET(cc, 1);
    while (*alternative == OP_ALT)
      {
      max_chars = scan_prefix(common, alternative + 1 + LINK_SIZE, chars, max_chars, rec_count);
      if (max_chars == 0)
        return consumed;
      alternative += GET(alternative, 1);
      }

    if (*cc == OP_CBRA || *cc == OP_CBRAPOS)
      cc += IMM2_SIZE;
    cc += 1 + LINK_SIZE;
    continue;

    case OP_CLASS:
    if (common->utf && !is_char7_bitset((const sljit_u8 *)(cc + 1), FALSE))
      return consumed;
    class = TRUE;
    break;

    case OP_NCLASS:
    if (common->utf) return consumed;
    class = TRUE;
    break;

    case OP_XCLASS:
    if (common->utf) return consumed;
    any = TRUE;
    cc += GET(cc, 1);
    break;

    case OP_DIGIT:
    if (common->utf && !is_char7_bitset((const sljit_u8 *)common->ctypes - cbit_length + cbit_digit, FALSE))
      return consumed;
    any = TRUE;
    cc++;
    break;

    case OP_WHITESPACE:
    if (common->utf && !is_char7_bitset((const sljit_u8 *)common->ctypes - cbit_length + cbit_space, FALSE))
      return consumed;
    any = TRUE;
    cc++;
    break;

    case OP_WORDCHAR:
    if (common->utf && !is_char7_bitset((const sljit_u8 *)common->ctypes - cbit_length + cbit_word, FALSE))
      return consumed;
    any = TRUE;
    cc++;
    break;

    case OP_NOT:
    case OP_NOTI:
    cc++;
    /* Fall through. */
    case OP_NOT_DIGIT:
    case OP_NOT_WHITESPACE:
    case OP_NOT_WORDCHAR:
    case OP_ANY:
    case OP_ALLANY:
    if (common->utf) return consumed;
    any = TRUE;
    cc++;
    break;

    case OP_NOTPROP:
    case OP_PROP:
    if (common->utf) return consumed;
    any = TRUE;
    cc += 1 + 2;
    break;

    case OP_TYPEEXACT:
    repeat = GET2(cc, 1);
    cc += 1 + IMM2_SIZE;
    continue;

    case OP_NOTEXACT:
    case OP_NOTEXACTI:
    if (common->utf) return consumed;
    any = TRUE;
    repeat = GET2(cc, 1);
    cc += 1 + IMM2_SIZE + 1;
    break;

    default:
    return consumed;
    }

  if (any)
    {
    do
      {
      chars[0] = 255;

      consumed++;
      if (--max_chars == 0)
        return consumed;
      chars += MAX_DIFF_CHARS;
      }
    while (--repeat > 0);

    repeat = 1;
    continue;
    }

  if (class)
    {
    bytes = (sljit_u8*) (cc + 1);
    cc += 1 + 32 / sizeof(pcre_uchar);

    switch (*cc)
      {
      case OP_CRSTAR:
      case OP_CRMINSTAR:
      case OP_CRPOSSTAR:
      case OP_CRQUERY:
      case OP_CRMINQUERY:
      case OP_CRPOSQUERY:
      max_chars = scan_prefix(common, cc + 1, chars, max_chars, rec_count);
      if (max_chars == 0)
        return consumed;
      break;

      default:
      case OP_CRPLUS:
      case OP_CRMINPLUS:
      case OP_CRPOSPLUS:
      break;

      case OP_CRRANGE:
      case OP_CRMINRANGE:
      case OP_CRPOSRANGE:
      repeat = GET2(cc, 1);
      if (repeat <= 0)
        return consumed;
      break;
      }

    do
      {
      if (bytes[31] & 0x80)
        chars[0] = 255;
      else if (chars[0] != 255)
        {
        bytes_end = bytes + 32;
        chr = 0;
        do
          {
          byte = *bytes++;
          SLJIT_ASSERT((chr & 0x7) == 0);
          if (byte == 0)
            chr += 8;
          else
            {
            do
              {
              if ((byte & 0x1) != 0)
                add_prefix_char(chr, chars);
              byte >>= 1;
              chr++;
              }
            while (byte != 0);
            chr = (chr + 7) & ~7;
            }
          }
        while (chars[0] != 255 && bytes < bytes_end);
        bytes = bytes_end - 32;
        }

      consumed++;
      if (--max_chars == 0)
        return consumed;
      chars += MAX_DIFF_CHARS;
      }
    while (--repeat > 0);

    switch (*cc)
      {
      case OP_CRSTAR:
      case OP_CRMINSTAR:
      case OP_CRPOSSTAR:
      return consumed;

      case OP_CRQUERY:
      case OP_CRMINQUERY:
      case OP_CRPOSQUERY:
      cc++;
      break;

      case OP_CRRANGE:
      case OP_CRMINRANGE:
      case OP_CRPOSRANGE:
      if (GET2(cc, 1) != GET2(cc, 1 + IMM2_SIZE))
        return consumed;
      cc += 1 + 2 * IMM2_SIZE;
      break;
      }

    repeat = 1;
    continue;
    }

  len = 1;
  if (common->utf && HAS_EXTRALEN(*cc)) len += GET_EXTRALEN(*cc);

  if (caseless && char_has_othercase(common, cc))
    {
    if (common->utf)
      {
      GETCHAR(chr, cc);
      if ((int)PRIV(ord2utf)(char_othercase(common, chr), othercase) != len)
        return consumed;
      }
    else
      {
      chr = *cc;
      othercase[0] = TABLE_GET(chr, common->fcc, chr);
      }
    }
  else
    {
    caseless = FALSE;
    othercase[0] = 0; /* Stops compiler warning - PH */
    }

  len_save = len;
  cc_save = cc;
  while (TRUE)
    {
    oc = othercase;
    do
      {
      chr = *cc;
      add_prefix_char(*cc, chars);

      if (caseless)
        add_prefix_char(*oc, chars);

      len--;
      consumed++;
      if (--max_chars == 0)
        return consumed;
      chars += MAX_DIFF_CHARS;
      cc++;
      oc++;
      }
    while (len > 0);

    if (--repeat == 0)
      break;

    len = len_save;
    cc = cc_save;
    }

  repeat = 1;
  if (last)
    return consumed;
  }
}
