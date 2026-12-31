// compile_char1_matchingpath from the published source of PCRE 8.41 (sljit/sljitLir.c, pcre_jit_compile.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Stack-less Just-In-Time compiler. Copyright Zoltan Herczeg (hzmester@freemail.hu). All rights reserved.
// Written by Philip Hazel. Copyright (c) 1997-2013 University of Cambridge. All rights reserved.
// The machine code generator part (this module) was written by Zoltan Herczeg. Copyright (c) 2010-2013.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// sub_0000000141265420 is sljit's emit_op1.
// sub_0000000141267490 is sljit's emit_op2.
// sub_0000000141267930 is sljit's emit_label.
// sub_00000001412679C0 is sljit's emit_jump.
// sub_0000000141268050 is sljit's emit_cmp.
// iblis: lang:c

#include <stddef.h>

#define LINK_SIZE 2
typedef unsigned char pcre_uint8;
typedef unsigned short pcre_uint16;
typedef unsigned int pcre_uint32;
typedef int pcre_int32;
typedef unsigned char pcre_uchar;
#define IN_UCHARS(x) (x)
#define MAX_255(c) 1
#define TABLE_GET(c, table, default) ((table)[c])
#define NLTYPE_FIXED    0
#define GET(a,n) \
  (((a)[n] << 8) | (a)[(n)+1])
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
#define GETUTF8LEN(c, eptr, len) \
    { \
    if ((c & 0x20) == 0) \
      { \
      c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); \
      len++; \
      } \
    else if ((c & 0x10)  == 0) \
      { \
      c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); \
      len += 2; \
      } \
    else if ((c & 0x08)  == 0) \
      {\
      c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | \
          ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); \
      len += 3; \
      } \
    else if ((c & 0x04)  == 0) \
      { \
      c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | \
          ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | \
          (eptr[4] & 0x3f); \
      len += 4; \
      } \
    else \
      {\
      c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | \
          ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | \
          ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); \
      len += 5; \
      } \
    }
#define GETCHARLEN(c, eptr, len) \
  c = *eptr; \
  if (c >= 0xc0) GETUTF8LEN(c, eptr, len);
typedef int BOOL;
#define FALSE   0
#define TRUE    1
#define CHAR_CR                     '\015'
#define CHAR_LF                     '\012'
#define CHAR_NL                     CHAR_LF
#define XCL_HASPROP   0x04
#define XCL_END       0
#define XCL_PROP      3
#define XCL_NOTPROP   4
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
enum { JIT_COMPILE, JIT_PARTIAL_SOFT_COMPILE, JIT_PARTIAL_HARD_COMPILE,
       JIT_NUMBER_OF_COMPILE_MODES };
#define ctype_space   0x01
#define ctype_digit   0x04
#define ctype_word    0x10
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
#define SLJIT_LIKELY(x)		(x)
#define SLJIT_UNLIKELY(x)	(x)
#define SLJIT_INLINE __inline
#define SLJIT_UNUSED_ARG(arg) (void)arg
#define SLJIT_API_FUNC_ATTRIBUTE static
typedef unsigned char sljit_u8;
typedef unsigned short int sljit_u16;
typedef unsigned int sljit_u32;
typedef signed int sljit_s32;
typedef unsigned __int64 sljit_uw;
typedef __int64 sljit_sw;
#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_ASSERT(x) \
	do { } while (0)
#define SLJIT_UNREACHABLE() \
	do { } while (0)
#define SLJIT_UNUSED		0
#define SLJIT_R0	1
#define SLJIT_R1	2
#define SLJIT_R2	3
#define SLJIT_R3	4
#define SLJIT_S0	(SLJIT_NUMBER_OF_REGISTERS)
#define SLJIT_S1	(SLJIT_NUMBER_OF_REGISTERS - 1)
#define SLJIT_SP	(SLJIT_NUMBER_OF_REGISTERS + 1)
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
#define SLJIT_MEM		0x80
#define SLJIT_MEM1(r1)		(SLJIT_MEM | (r1))
#define SLJIT_MEM2(r1, r2)	(SLJIT_MEM | (r1) | ((r2) << 8))
#define SLJIT_IMM		0x40
#define SLJIT_SET_Z			0x0200
#define SLJIT_OP1_BASE			32
#define SLJIT_MOV			(SLJIT_OP1_BASE + 0)
#define SLJIT_MOV_U8			(SLJIT_OP1_BASE + 1)
#define SLJIT_MOV_U32			(SLJIT_OP1_BASE + 5)
#define SLJIT_OP2_BASE			96
#define SLJIT_ADD			(SLJIT_OP2_BASE + 0)
#define SLJIT_AND			(SLJIT_OP2_BASE + 5)
#define SLJIT_OR			(SLJIT_OP2_BASE + 6)
#define SLJIT_SHL			(SLJIT_OP2_BASE + 8)
#define SLJIT_LSHR			(SLJIT_OP2_BASE + 9)
#define SLJIT_EQUAL			0
#define SLJIT_ZERO			0
#define SLJIT_NOT_EQUAL			1
#define SLJIT_NOT_ZERO			1
#define SLJIT_LESS			2
#define SLJIT_GREATER_EQUAL		3
#define SLJIT_GREATER			4
#define SLJIT_JUMP			24
#define SLJIT_FAST_CALL			25
#define SLJIT_OFFSETOF(base, member) ((sljit_sw)(&((base*)0x10)->member) - 0x10)
#define CHECK_ERROR_PTR() \
	do { \
		if (SLJIT_UNLIKELY(compiler->error)) \
			return NULL; \
	} while (0)
#define JUMP_LABEL	0x1
#define JUMP_ADDR	0x2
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
typedef struct compare_context {
  int length;
  int sourcereg;
  int ucharptr;
  union {
    sljit_s32 asint;
    sljit_u16 asushort;
    sljit_u8 asbyte;
    sljit_u8 asuchars[4];
  } c;
  union {
    sljit_s32 asint;
    sljit_u16 asushort;
    sljit_u8 asbyte;
    sljit_u8 asuchars[4];
  } oc;
} compare_context;
#define TMP1          SLJIT_R0
#define TMP2          SLJIT_R2
#define TMP3          SLJIT_R3
#define STR_PTR       SLJIT_S0
#define STR_END       SLJIT_S1
#define STACK_TOP     SLJIT_R1
#define LOCALS0          (0 * sizeof(sljit_sw))
#define MOV_UCHAR  SLJIT_MOV_U8
#define DEFINE_COMPILER \
  struct sljit_compiler *compiler = common->compiler
#define OP1(op, dst, dstw, src, srcw) \
  sub_0000000141265420(compiler, (op), (dst), (dstw), (src), (srcw))
#define OP2(op, dst, dstw, src1, src1w, src2, src2w) \
  sub_0000000141267490(compiler, (op), (dst), (dstw), (src1), (src1w), (src2), (src2w))
#define LABEL() \
  sub_0000000141267930(compiler)
#define JUMP(type) \
  sub_00000001412679C0(compiler, (type))
#define JUMPTO(type, label) \
  sljit_set_label(sub_00000001412679C0(compiler, (type)), (label))
#define JUMPHERE(jump) \
  sljit_set_label((jump), sub_0000000141267930(compiler))
#define SET_LABEL(jump, label) \
  sljit_set_label((jump), (label))
#define READ_CHAR_MAX 0x7fffffff

extern const pcre_uint32 _pcre_ucp_gbtable[];   // 0x00000001415ECA58
#define _pcre_utf8_table4 g_00000001415ED470
extern const pcre_uint8 g_00000001415ED470[64];   // 0x00000001415ED470
// iblis: differs this is PCRE's own type; the record names it its own way
#define _pcre_ucd_records g_00000001415EDA00
extern const ucd_record g_00000001415EDA00[720];   // 0x00000001415EDA00
// iblis: differs this is PCRE's own type; the record names it its own way
#define _pcre_ucd_stage1 g_00000001415EF080
extern const pcre_uint8 g_00000001415EF080[8704];   // 0x00000001415EF080
// iblis: differs this is PCRE's own type; the record names it its own way
#define _pcre_ucd_stage2 g_00000001415F13C0
extern const pcre_uint16 g_00000001415F13C0[29056];   // 0x00000001415F13C0
// iblis: differs this is PCRE's own type; the record names it its own way
#define ensure_abuf sub_0000000141263620
void* sub_0000000141263620(struct sljit_compiler *compiler, sljit_uw size);   // 0x0000000141263620
// iblis: differs this is PCRE's own prototype; the record names the types its own way
sljit_s32 sub_0000000141265420(struct sljit_compiler *compiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x0000000141265420
// iblis: differs this is PCRE's own prototype; the record names the types its own way
sljit_s32 sub_0000000141267490(struct sljit_compiler *compiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141267490
// iblis: differs this is PCRE's own prototype; the record names the types its own way
struct sljit_label* sub_0000000141267930(struct sljit_compiler *compiler);   // 0x0000000141267930
// iblis: differs this is PCRE's own prototype; the record names the types its own way
struct sljit_jump* sub_00000001412679C0(struct sljit_compiler *compiler, sljit_s32 type);   // 0x00000001412679C0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
struct sljit_jump* sub_0000000141268050(struct sljit_compiler *compiler, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141268050
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define check_partial sub_000000014126B3A0
void sub_000000014126B3A0(compiler_common *common, BOOL force);   // 0x000000014126B3A0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define detect_partial_match sub_000000014126B6F0
void sub_000000014126B6F0(compiler_common *common, jump_list **backtracks);   // 0x000000014126B6F0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define read_char7_type sub_000000014126BA20
void sub_000000014126BA20(compiler_common *common, BOOL full_read);   // 0x000000014126BA20
// iblis: differs this is PCRE's own prototype; the record names the types its own way
void read_char_range(compiler_common *common, sljit_u32 min, sljit_u32 max, BOOL update_str_ptr);   // 0x000000014126BB70
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define read_char8_type sub_000000014126C320
void sub_000000014126C320(compiler_common *common, BOOL update_str_ptr);   // 0x000000014126C320
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define check_newlinechar sub_000000014126C750
void sub_000000014126C750(compiler_common *common, int nltype, jump_list **backtracks, BOOL jumpifmatch);   // 0x000000014126C750
// iblis: differs this is PCRE's own prototype; the record names the types its own way
BOOL check_class_ranges(compiler_common *common, const sljit_u8 *bits, BOOL nclass, BOOL invert, jump_list **backtracks);   // 0x0000000141271090
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define byte_sequence_compare sub_00000001412722D0
pcre_uchar *sub_00000001412722D0(compiler_common *common, BOOL caseless, pcre_uchar *cc, compare_context *context, jump_list **backtracks);   // 0x00000001412722D0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
void compile_xclass_matchingpath(compiler_common *common, pcre_uchar *cc, jump_list **backtracks);   // 0x00000001412725D0

static void* sljit_alloc_memory(struct sljit_compiler *compiler, sljit_s32 size);

static void sljit_set_label(struct sljit_jump *jump, struct sljit_label* label);

static void sljit_set_current_flags(struct sljit_compiler *compiler, sljit_s32 current_flags);

static void sljit_set_label(struct sljit_jump *jump, struct sljit_label* label)
{
	if (SLJIT_LIKELY(!!jump) && SLJIT_LIKELY(!!label)) {
		jump->flags &= ~JUMP_ADDR;
		jump->flags |= JUMP_LABEL;
		jump->u.label = label;
	}
}

static void sljit_set_current_flags(struct sljit_compiler *compiler, sljit_s32 current_flags)
{
	SLJIT_UNUSED_ARG(compiler);
	SLJIT_UNUSED_ARG(current_flags);

}

static void* sljit_alloc_memory(struct sljit_compiler *compiler, sljit_s32 size)
{
	CHECK_ERROR_PTR();

	if (size <= 0 || size > 128)
		return NULL;
	size = (size + 7) & ~7;
/* non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round */
{ int zk; for (zk = 0; zk < 0; zk++) ; }
	return ensure_abuf(compiler, size);
}

#define CMP		(  7 << 3)

#undef CMP

#define CMP(type, src1, src1w, src2, src2w) \
  sub_0000000141268050(compiler, (type), (src1), (src1w), (src2), (src2w))

static __forceinline BOOL is_powerof2(unsigned int value)
{
return (value & (value - 1)) == 0;
}

static __forceinline void set_jumps(jump_list *list, struct sljit_label *label)
{
while (list)
  {
  /* sljit_set_label is clever enough to do nothing
  if either the jump or the label is NULL. */
  SET_LABEL(list->jump, label);
  list = list->next;
  }
}

static __forceinline void add_jump(struct sljit_compiler *compiler, jump_list **list, struct sljit_jump *jump)
{
jump_list *list_item = sljit_alloc_memory(compiler, sizeof(jump_list));
/* non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round */
{ int zk; for (zk = 0; zk < 0; zk++) ; }
if (list_item)
  {
  list_item->next = *list;
  list_item->jump = jump;
  *list = list_item;
  }
}

// 0x000000014126B0F0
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

// 0x000000014126B210
static __declspec(noinline) unsigned int char_get_othercase_bit(compiler_common *common, pcre_uchar *cc)
{
/* Detects if the character and its othercase has only 1 bit difference. */
unsigned int c, oc, bit;
int n;

if (common->utf)
  {
  GETCHAR(c, cc);
  if (c <= 127)
    oc = common->fcc[c];
  else
    {
    oc = UCD_OTHERCASE(c);
    }
  }
else
  {
  c = *cc;
  oc = TABLE_GET(c, common->fcc, c);
  }

SLJIT_ASSERT(c != oc);

bit = c ^ oc;
/* Optimized for English alphabet. */
if (c <= 127 && bit == 0x20)
  return (0 << 8) | 0x20;

/* Since c != oc, they must have at least 1 bit difference. */
if (!is_powerof2(bit))
  return 0;


if (common->utf && c > 127)
  {
  n = GET_EXTRALEN(*cc);
  while ((bit & 0x3f) == 0)
    {
    n--;
    bit >>= 6;
    }
  return (n << 8) | bit;
  }
return (0 << 8) | bit;

}

// 0x000000014126B4D0
static __declspec(noinline) void check_str_end(compiler_common *common, jump_list **end_reached)
{
/* Does not affect registers. Usually used in a tight spot. */
DEFINE_COMPILER;
struct sljit_jump *jump;

if (common->mode == JIT_COMPILE)
  {
  add_jump(compiler, end_reached, CMP(SLJIT_GREATER_EQUAL, STR_PTR, 0, STR_END, 0));
  return;
  }

jump = CMP(SLJIT_LESS, STR_PTR, 0, STR_END, 0);
if (common->mode == JIT_PARTIAL_SOFT_COMPILE)
  {
  add_jump(compiler, end_reached, CMP(SLJIT_GREATER_EQUAL, SLJIT_MEM1(SLJIT_SP), common->start_used_ptr, STR_PTR, 0));
  OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), common->hit_start, SLJIT_IMM, 0);
  add_jump(compiler, end_reached, JUMP(SLJIT_JUMP));
  }
else
  {
  add_jump(compiler, end_reached, CMP(SLJIT_GREATER_EQUAL, SLJIT_MEM1(SLJIT_SP), common->start_used_ptr, STR_PTR, 0));
  if (common->partialmatchlabel != NULL)
    JUMPTO(SLJIT_JUMP, common->partialmatchlabel);
  else
    add_jump(compiler, &common->partialmatch, JUMP(SLJIT_JUMP));
  }
JUMPHERE(jump);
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

static __forceinline void read_char(compiler_common *common)
{
read_char_range(common, 0, READ_CHAR_MAX, TRUE);
}

// 0x0000000141275E80
pcre_uchar *compile_char1_matchingpath(compiler_common *common, pcre_uchar type, pcre_uchar *cc, jump_list **backtracks, BOOL check_str_ptr)
{
DEFINE_COMPILER;
int length;
unsigned int c, oc, bit;
compare_context context;
struct sljit_jump *jump[3];
jump_list *end_list;
struct sljit_label *label;
pcre_uchar propdata[5];

switch(type)
  {
  case OP_NOT_DIGIT:
  case OP_DIGIT:
  /* Digits are usually 0-9, so it is worth to optimize them. */
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  if (common->utf && is_char7_bitset((const sljit_u8 *)common->ctypes - cbit_length + cbit_digit, FALSE))
    read_char7_type(common, type == OP_NOT_DIGIT);
  else
    read_char8_type(common, type == OP_NOT_DIGIT);
    /* Flip the starting bit in the negative case. */
  OP2(SLJIT_AND | SLJIT_SET_Z, SLJIT_UNUSED, 0, TMP1, 0, SLJIT_IMM, ctype_digit);
  add_jump(compiler, backtracks, JUMP(type == OP_DIGIT ? SLJIT_ZERO : SLJIT_NOT_ZERO));
  return cc;

  case OP_NOT_WHITESPACE:
  case OP_WHITESPACE:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  if (common->utf && is_char7_bitset((const sljit_u8 *)common->ctypes - cbit_length + cbit_space, FALSE))
    read_char7_type(common, type == OP_NOT_WHITESPACE);
  else
    read_char8_type(common, type == OP_NOT_WHITESPACE);
  OP2(SLJIT_AND | SLJIT_SET_Z, SLJIT_UNUSED, 0, TMP1, 0, SLJIT_IMM, ctype_space);
  add_jump(compiler, backtracks, JUMP(type == OP_WHITESPACE ? SLJIT_ZERO : SLJIT_NOT_ZERO));
  return cc;

  case OP_NOT_WORDCHAR:
  case OP_WORDCHAR:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  if (common->utf && is_char7_bitset((const sljit_u8 *)common->ctypes - cbit_length + cbit_word, FALSE))
    read_char7_type(common, type == OP_NOT_WORDCHAR);
  else
    read_char8_type(common, type == OP_NOT_WORDCHAR);
  OP2(SLJIT_AND | SLJIT_SET_Z, SLJIT_UNUSED, 0, TMP1, 0, SLJIT_IMM, ctype_word);
  add_jump(compiler, backtracks, JUMP(type == OP_WORDCHAR ? SLJIT_ZERO : SLJIT_NOT_ZERO));
  return cc;

  case OP_ANY:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  read_char_range(common, common->nlmin, common->nlmax, TRUE);
  if (common->nltype == NLTYPE_FIXED && common->newline > 255)
    {
    jump[0] = CMP(SLJIT_NOT_EQUAL, TMP1, 0, SLJIT_IMM, (common->newline >> 8) & 0xff);
    end_list = NULL;
    if (common->mode != JIT_PARTIAL_HARD_COMPILE)
      add_jump(compiler, &end_list, CMP(SLJIT_GREATER_EQUAL, STR_PTR, 0, STR_END, 0));
    else
      check_str_end(common, &end_list);

    OP1(MOV_UCHAR, TMP1, 0, SLJIT_MEM1(STR_PTR), 0);
    add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, common->newline & 0xff));
    set_jumps(end_list, LABEL());
    JUMPHERE(jump[0]);
    }
  else
    check_newlinechar(common, common->nltype, backtracks, TRUE);
  return cc;

  case OP_ALLANY:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  if (common->utf)
    {
    OP1(MOV_UCHAR, TMP1, 0, SLJIT_MEM1(STR_PTR), 0);
    OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
    jump[0] = CMP(SLJIT_LESS, TMP1, 0, SLJIT_IMM, 0xc0);
    OP1(SLJIT_MOV_U8, TMP1, 0, SLJIT_MEM1(TMP1), (sljit_sw)PRIV(utf8_table4) - 0xc0);
    OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, TMP1, 0);
    JUMPHERE(jump[0]);
    return cc;
    }
  OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
  return cc;

  case OP_ANYBYTE:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
  return cc;

  case OP_NOTPROP:
  case OP_PROP:
  propdata[0] = XCL_HASPROP;
  propdata[1] = type == OP_NOTPROP ? XCL_NOTPROP : XCL_PROP;
  propdata[2] = cc[0];
  propdata[3] = cc[1];
  propdata[4] = XCL_END;
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  compile_xclass_matchingpath(common, propdata, backtracks);
  return cc + 2;

  case OP_ANYNL:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  read_char_range(common, common->bsr_nlmin, common->bsr_nlmax, FALSE);
  jump[0] = CMP(SLJIT_NOT_EQUAL, TMP1, 0, SLJIT_IMM, CHAR_CR);
  /* We don't need to handle soft partial matching case. */
  end_list = NULL;
  if (common->mode != JIT_PARTIAL_HARD_COMPILE)
    add_jump(compiler, &end_list, CMP(SLJIT_GREATER_EQUAL, STR_PTR, 0, STR_END, 0));
  else
    check_str_end(common, &end_list);
  OP1(MOV_UCHAR, TMP1, 0, SLJIT_MEM1(STR_PTR), 0);
  jump[1] = CMP(SLJIT_NOT_EQUAL, TMP1, 0, SLJIT_IMM, CHAR_NL);
  OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
  jump[2] = JUMP(SLJIT_JUMP);
  JUMPHERE(jump[0]);
  check_newlinechar(common, common->bsr_nltype, backtracks, FALSE);
  set_jumps(end_list, LABEL());
  JUMPHERE(jump[1]);
  JUMPHERE(jump[2]);
  return cc;

  case OP_NOT_HSPACE:
  case OP_HSPACE:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  read_char_range(common, 0x9, 0x3000, type == OP_NOT_HSPACE);
  add_jump(compiler, &common->hspace, JUMP(SLJIT_FAST_CALL));
  sljit_set_current_flags(compiler, SLJIT_SET_Z);
  add_jump(compiler, backtracks, JUMP(type == OP_NOT_HSPACE ? SLJIT_NOT_ZERO : SLJIT_ZERO));
  return cc;

  case OP_NOT_VSPACE:
  case OP_VSPACE:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  read_char_range(common, 0xa, 0x2029, type == OP_NOT_VSPACE);
  add_jump(compiler, &common->vspace, JUMP(SLJIT_FAST_CALL));
  sljit_set_current_flags(compiler, SLJIT_SET_Z);
  add_jump(compiler, backtracks, JUMP(type == OP_NOT_VSPACE ? SLJIT_NOT_ZERO : SLJIT_ZERO));
  return cc;

  case OP_EXTUNI:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  read_char(common);
  add_jump(compiler, &common->getucd, JUMP(SLJIT_FAST_CALL));
  OP1(SLJIT_MOV, TMP1, 0, SLJIT_IMM, (sljit_sw)PRIV(ucd_records) + SLJIT_OFFSETOF(ucd_record, gbprop));
  /* Optimize register allocation: use a real register. */
  OP1(SLJIT_MOV, SLJIT_MEM1(SLJIT_SP), LOCALS0, STACK_TOP, 0);
  OP1(SLJIT_MOV_U8, STACK_TOP, 0, SLJIT_MEM2(TMP1, TMP2), 3);

  label = LABEL();
  jump[0] = CMP(SLJIT_GREATER_EQUAL, STR_PTR, 0, STR_END, 0);
  OP1(SLJIT_MOV, TMP3, 0, STR_PTR, 0);
  read_char(common);
  add_jump(compiler, &common->getucd, JUMP(SLJIT_FAST_CALL));
  OP1(SLJIT_MOV, TMP1, 0, SLJIT_IMM, (sljit_sw)PRIV(ucd_records) + SLJIT_OFFSETOF(ucd_record, gbprop));
  OP1(SLJIT_MOV_U8, TMP2, 0, SLJIT_MEM2(TMP1, TMP2), 3);

  OP2(SLJIT_SHL, STACK_TOP, 0, STACK_TOP, 0, SLJIT_IMM, 2);
  OP1(SLJIT_MOV_U32, TMP1, 0, SLJIT_MEM1(STACK_TOP), (sljit_sw)PRIV(ucp_gbtable));
  OP1(SLJIT_MOV, STACK_TOP, 0, TMP2, 0);
  OP2(SLJIT_SHL, TMP2, 0, SLJIT_IMM, 1, TMP2, 0);
  OP2(SLJIT_AND | SLJIT_SET_Z, SLJIT_UNUSED, 0, TMP1, 0, TMP2, 0);
  JUMPTO(SLJIT_NOT_ZERO, label);

  OP1(SLJIT_MOV, STR_PTR, 0, TMP3, 0);
  JUMPHERE(jump[0]);
  OP1(SLJIT_MOV, STACK_TOP, 0, SLJIT_MEM1(SLJIT_SP), LOCALS0);

  if (common->mode == JIT_PARTIAL_HARD_COMPILE)
    {
    jump[0] = CMP(SLJIT_LESS, STR_PTR, 0, STR_END, 0);
    /* Since we successfully read a char above, partial matching must occure. */
    check_partial(common, TRUE);
    JUMPHERE(jump[0]);
    }
  return cc;

  case OP_CHAR:
  case OP_CHARI:
  length = 1;
  if (common->utf && HAS_EXTRALEN(*cc)) length += GET_EXTRALEN(*cc);
  if (common->mode == JIT_COMPILE && check_str_ptr
      && (type == OP_CHAR || !char_has_othercase(common, cc) || char_get_othercase_bit(common, cc) != 0))
    {
    OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(length));
    add_jump(compiler, backtracks, CMP(SLJIT_GREATER, STR_PTR, 0, STR_END, 0));

    context.length = IN_UCHARS(length);
    context.sourcereg = -1;
    context.ucharptr = 0;
    return byte_sequence_compare(common, type == OP_CHARI, cc, &context, backtracks);
    }

  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  if (common->utf)
    {
    GETCHAR(c, cc);
    }
  else
    c = *cc;

  if (type == OP_CHAR || !char_has_othercase(common, cc))
    {
    read_char_range(common, c, c, FALSE);
    add_jump(compiler, backtracks, CMP(SLJIT_NOT_EQUAL, TMP1, 0, SLJIT_IMM, c));
    return cc + length;
    }
  oc = char_othercase(common, c);
  read_char_range(common, c < oc ? c : oc, c > oc ? c : oc, FALSE);
  bit = c ^ oc;
/* non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round */
{ int zk; for (zk = 0; zk < 0; zk++) ; }
  if (is_powerof2(bit))
    {
    OP2(SLJIT_OR, TMP1, 0, TMP1, 0, SLJIT_IMM, bit);
    add_jump(compiler, backtracks, CMP(SLJIT_NOT_EQUAL, TMP1, 0, SLJIT_IMM, c | bit));
    return cc + length;
    }
  jump[0] = CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, c);
  add_jump(compiler, backtracks, CMP(SLJIT_NOT_EQUAL, TMP1, 0, SLJIT_IMM, oc));
  JUMPHERE(jump[0]);
  return cc + length;

  case OP_NOT:
  case OP_NOTI:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  length = 1;
  if (common->utf)
    {
    c = *cc;
    if (c < 128)
      {
      OP1(SLJIT_MOV_U8, TMP1, 0, SLJIT_MEM1(STR_PTR), 0);
      if (type == OP_NOT || !char_has_othercase(common, cc))
        add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, c));
      else
        {
        /* Since UTF8 code page is fixed, we know that c is in [a-z] or [A-Z] range. */
        OP2(SLJIT_OR, TMP2, 0, TMP1, 0, SLJIT_IMM, 0x20);
        add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP2, 0, SLJIT_IMM, c | 0x20));
        }
      /* Skip the variable-length character. */
      OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, SLJIT_IMM, IN_UCHARS(1));
      jump[0] = CMP(SLJIT_LESS, TMP1, 0, SLJIT_IMM, 0xc0);
      OP1(MOV_UCHAR, TMP1, 0, SLJIT_MEM1(TMP1), (sljit_sw)PRIV(utf8_table4) - 0xc0);
      OP2(SLJIT_ADD, STR_PTR, 0, STR_PTR, 0, TMP1, 0);
      JUMPHERE(jump[0]);
      return cc + 1;
      }
    else
      {
      GETCHARLEN(c, cc, length);
      }
    }
  else
    c = *cc;

  if (type == OP_NOT || !char_has_othercase(common, cc))
    {
    read_char_range(common, c, c, TRUE);
    add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, c));
    }
  else
    {
    oc = char_othercase(common, c);
    read_char_range(common, c < oc ? c : oc, c > oc ? c : oc, TRUE);
    bit = c ^ oc;
    if (is_powerof2(bit))
      {
      OP2(SLJIT_OR, TMP1, 0, TMP1, 0, SLJIT_IMM, bit);
      add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, c | bit));
      }
    else
      {
      add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, c));
      add_jump(compiler, backtracks, CMP(SLJIT_EQUAL, TMP1, 0, SLJIT_IMM, oc));
      }
    }
  return cc + length;

  case OP_CLASS:
  case OP_NCLASS:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);

  bit = (common->utf && is_char7_bitset((const sljit_u8 *)cc, type == OP_NCLASS)) ? 127 : 255;
  read_char_range(common, 0, bit, type == OP_NCLASS);

  if (check_class_ranges(common, (const sljit_u8 *)cc, type == OP_NCLASS, FALSE, backtracks))
    return cc + 32 / sizeof(pcre_uchar);

  jump[0] = NULL;
  if (common->utf)
    {
    jump[0] = CMP(SLJIT_GREATER, TMP1, 0, SLJIT_IMM, bit);
    if (type == OP_CLASS)
      {
      add_jump(compiler, backtracks, jump[0]);
      jump[0] = NULL;
      }
    }

  OP2(SLJIT_AND, TMP2, 0, TMP1, 0, SLJIT_IMM, 0x7);
  OP2(SLJIT_LSHR, TMP1, 0, TMP1, 0, SLJIT_IMM, 3);
  OP1(SLJIT_MOV_U8, TMP1, 0, SLJIT_MEM1(TMP1), (sljit_sw)cc);
  OP2(SLJIT_SHL, TMP2, 0, SLJIT_IMM, 1, TMP2, 0);
  OP2(SLJIT_AND | SLJIT_SET_Z, SLJIT_UNUSED, 0, TMP1, 0, TMP2, 0);
  add_jump(compiler, backtracks, JUMP(SLJIT_ZERO));

  if (jump[0] != NULL)
    JUMPHERE(jump[0]);
  return cc + 32 / sizeof(pcre_uchar);

  case OP_XCLASS:
  if (check_str_ptr)
    detect_partial_match(common, backtracks);
  compile_xclass_matchingpath(common, cc + LINK_SIZE, backtracks);
  return cc + GET(cc, 0) - 1;
  }
SLJIT_UNREACHABLE();
return cc;
}
