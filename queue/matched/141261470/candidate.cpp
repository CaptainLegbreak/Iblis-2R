// set_type_bits from the published source of PCRE 8.41 (pcre_ord2utf8.c, pcre_study.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Written by Philip Hazel. Copyright (c) 1997-2012 University of Cambridge. All rights reserved.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// iblis: lang:c


typedef unsigned char pcre_uint8;
typedef unsigned short pcre_uint16;
typedef unsigned int pcre_uint32;
typedef unsigned char pcre_uchar;
typedef int BOOL;
typedef struct open_capitem {
  struct open_capitem *next;
  pcre_uint16 number;
  pcre_uint16 flag;
} open_capitem;
typedef struct named_group {
  const pcre_uchar  *name;
  int                length;
  pcre_uint32        number;
} named_group;
typedef struct compile_data {
  const pcre_uint8 *lcc;
  const pcre_uint8 *fcc;
  const pcre_uint8 *cbits;
  const pcre_uint8 *ctypes;
  const pcre_uchar *start_workspace;
  const pcre_uchar *start_code;
  const pcre_uchar *start_pattern;
  const pcre_uchar *end_pattern;
  pcre_uchar *hwm;
  open_capitem *open_caps;
  named_group *named_groups;
  pcre_uchar *name_table;
  int  names_found;
  int  name_entry_size;
  int  named_group_list_size;
  int  workspace_size;
  unsigned int bracount;
  int  final_bracount;
  int  max_lookbehind;
  int  top_backref;
  unsigned int backref_map;
  unsigned int namedrefcount;
  int  parens_depth;
  int  assert_depth;
  pcre_uint32 external_options;
  pcre_uint32 external_flags;
  int  req_varyopt;
  BOOL had_accept;
  BOOL had_pruneorskip;
  BOOL check_lookbehind;
  BOOL dupnames;
  BOOL dupgroups;
  BOOL iscondassert;
  int  nltype;
  int  nllen;
  pcre_uchar nl[4];
} compile_data;
#define PRIV(name) _pcre_##name
#define SET_BIT(c) start_bits[c/8] |= (1 << (c&7))

#define _pcre_utf8_table1_size 6   // a const of pcre_tables.c, which the link folded
extern const int _pcre_utf8_table1[6];   // 0x00000001415ECF38
extern const int _pcre_utf8_table2[6];   // 0x00000001415ED458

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

// `__restrict` on `cd` is not in PCRE's source; it says what link-time code generation knew. Proof that `start_bits` never overlaps *cd or
// the tables it points to: the function's address is taken nowhere in the image, and its four calls (0x141261ACA, 0x141261E3D,
// 0x141261E75, 0x141261EB3) are in set_start_bits (0x1412617F0), which hands on its own `start_bits` and `cd`. set_start_bits is called by
// itself (0x1412618A1, 0x14126191F) with the same two, and by pcre_study (0x1412621C1) with two locals of its own: start_bits[32] at
// [rsp+100h] and compile_block at [rsp+40h]. The tables are the pattern's or the library's, never pcre_study's stack.
// 0x0000000141261470
void set_type_bits(pcre_uint8 *start_bits, int cbit_type, unsigned int table_limit, compile_data * __restrict cd)
{
register pcre_uint32 c;
for (c = 0; c < table_limit; c++) start_bits[c] |= cd->cbits[c+cbit_type];
if (table_limit == 32) return;
for (c = 128; c < 256; c++)
  {
  if ((cd->cbits[c/8] & (1 << (c&7))) != 0)
    {
    pcre_uchar buff[6];
    (void)PRIV(ord2utf)(c, buff);
    SET_BIT(buff[0]);
    }
  }
}
