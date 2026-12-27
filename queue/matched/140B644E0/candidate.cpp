// iblis: lang:c
/* bzip2 compress.c: handle_compress, with copy_input_until_stop and add_pair_to_block, whose use of the registers it relies on. */
typedef unsigned char UChar;
typedef int Int32;
typedef unsigned int UInt32;
typedef unsigned char Bool;
#define True ((Bool)1)

#define False ((Bool)0)
#define BZ_M_RUNNING 2

typedef struct
{
    char* next_in;                          /* 0x00 */
    unsigned int avail_in;                  /* 0x08 */
    unsigned int total_in_lo32;             /* 0x0C */
    unsigned int total_in_hi32;             /* 0x10 */
    char* next_out;                         /* 0x18 */
    unsigned int avail_out;                 /* 0x20 */
    unsigned int total_out_lo32;            /* 0x24 */
    unsigned int total_out_hi32;            /* 0x28 */
    void* state;                            /* 0x30 */
} bz_stream;
typedef struct
{
    bz_stream* strm;                        /* 0x00 */
    Int32 mode;                             /* 0x08 */
    Int32 state;                            /* 0x0C */
    UInt32 avail_in_expect;                 /* 0x10 */
    char aUnk14[0x2C];
    UChar* block;                           /* 0x40 */
    char aUnk48[0x8];
    UChar* zbits;                           /* 0x50 */
    char aUnk58[0x4];
    UInt32 state_in_ch;                     /* 0x5C */
    Int32 state_in_len;                     /* 0x60 */
    Int32 rNToGo;                           /* 0x64 */
    Int32 rTPos;                            /* 0x68 */
    Int32 nblock;                           /* 0x6C */
    Int32 nblockMAX;                        /* 0x70 */
    Int32 numZ;                             /* 0x74 */
    Int32 state_out_pos;                    /* 0x78 */
    Int32 nInUse;                           /* 0x7C */
    Bool inUse[256];                        /* 0x80 */
    UChar unseqToSeq[256];                  /* 0x180 */
    UInt32 bsBuff;                          /* 0x280 */
    Int32 bsLive;                           /* 0x284 */
    UInt32 blockCRC;                        /* 0x288 */
    UInt32 combinedCRC;                     /* 0x28C */
    Int32 verbosity;                        /* 0x290 */
    Int32 blockNo;                          /* 0x294 */
} EState;

extern const UInt32 g_00000001415CA310[256];   // 0x00000001415CA310
/* BZ2_crc32Table */

#define BZ_UPDATE_CRC(crcVar,cha) \
{ \
   crcVar = (crcVar << 8) ^ g_00000001415CA310[(crcVar >> 24) ^ ((UChar)cha)]; \
}

// 0x0000000140B641E0
static __declspec(noinline) void add_pair_to_block ( EState* s )
{
   Int32 i;
   UChar ch = (UChar)(s->state_in_ch);
   /* the CRC stays in a register through the loop in the image */
   if (s->state_in_len > 0) {
      UInt32 blockCRC = s->blockCRC;
      for (i = 0; i < s->state_in_len; i++) {
         BZ_UPDATE_CRC( blockCRC, ch );
      }
      s->blockCRC = blockCRC;
   }
   s->inUse[s->state_in_ch] = True;
   switch (s->state_in_len) {
      case 1:
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         break;
      case 2:
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         break;
      case 3:
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         break;
      default:
         s->inUse[s->state_in_len-4] = True;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = (UChar)ch; s->nblock++;
         s->block[s->nblock] = ((UChar)(s->state_in_len-4));
         s->nblock++;
         break;
   }
}

#define ADD_CHAR_TO_BLOCK(zs,zchh0)               \
{                                                 \
   UInt32 zchh = (UInt32)(zchh0);                 \
   if (zchh != zs->state_in_ch &&                 \
       zs->state_in_len == 1) {                   \
      UChar ch = (UChar)(zs->state_in_ch);        \
      BZ_UPDATE_CRC( zs->blockCRC, ch );          \
      zs->inUse[zs->state_in_ch] = True;          \
      zs->block[zs->nblock] = (UChar)ch;          \
      zs->nblock++;                               \
      zs->state_in_ch = zchh;                     \
   }                                              \
   else                                           \
   if (zchh != zs->state_in_ch ||                 \
      zs->state_in_len == 255) {                  \
      if (zs->state_in_ch < 256)                  \
         add_pair_to_block ( zs );                \
      zs->state_in_ch = zchh;                     \
      zs->state_in_len = 1;                       \
   } else {                                       \
      zs->state_in_len++;                         \
   }                                              \
}

// 0x0000000140B64310
static __declspec(noinline) Bool copy_input_until_stop ( EState* s )
{
   Bool progress_in = False;

   if (s->mode == BZ_M_RUNNING) {

      /*-- fast track the common case --*/
      while (True) {
         /*-- block full? --*/
         if (s->nblock >= s->nblockMAX) break;
         /*-- no input? --*/
         if (s->strm->avail_in == 0) break;
         progress_in = True;
         ADD_CHAR_TO_BLOCK ( s, (UInt32)(*((UChar*)(s->strm->next_in))) );
         s->strm->next_in++;
         s->strm->avail_in--;
         s->strm->total_in_lo32++;
         if (s->strm->total_in_lo32 == 0) s->strm->total_in_hi32++;
      }

   } else {

      /*-- general, uncommon case --*/
      while (True) {
         /*-- block full? --*/
         if (s->nblock >= s->nblockMAX) break;
         /*-- no input? --*/
         if (s->strm->avail_in == 0) break;
         /*-- flush/finish end? --*/
         if (s->avail_in_expect == 0) break;
         progress_in = True;
         ADD_CHAR_TO_BLOCK ( s, (UInt32)(*((UChar*)(s->strm->next_in))) );
         s->strm->next_in++;
         s->strm->avail_in--;
         s->strm->total_in_lo32++;
         if (s->strm->total_in_lo32 == 0) s->strm->total_in_hi32++;
         s->avail_in_expect--;
      }
   }
   return progress_in;
}

#define BZ_M_FLUSHING 3
#define BZ_M_FINISHING 4
#define BZ_S_OUTPUT 1
#define BZ_S_INPUT 2
#define BZ_INITIALISE_CRC(crcVar) { crcVar = 0xffffffffL; }

void BZ2_compressBlock ( EState* s, Bool is_last_block );   // 0x0000000140B6BC30

static __forceinline void prepare_new_block ( EState* s )
{
   Int32 i;
   s->nblock = 0;
   s->numZ = 0;
   s->state_out_pos = 0;
   BZ_INITIALISE_CRC ( s->blockCRC );
   for (i = 0; i < 256; i++) s->inUse[i] = False;
   s->blockNo++;
}

static __forceinline void init_RL ( EState* s )
{
   s->state_in_ch  = 256;
   s->state_in_len = 0;
}

// 0x0000000140B63FC0
static __declspec(noinline) Bool isempty_RL ( EState* s )
{
   if (s->state_in_ch < 256 && s->state_in_len > 0)
      return False; else
      return True;
}

static __forceinline void flush_RL ( EState* s )
{
   if (s->state_in_ch < 256) add_pair_to_block ( s );
   init_RL ( s );
}

static __forceinline Bool copy_output_until_stop ( EState* s )
{
   Bool progress_out = False;

   while (True) {

      /*-- no output space? --*/
      if (s->strm->avail_out == 0) break;

      /*-- block done? --*/
      if (s->state_out_pos >= s->numZ) break;

      progress_out = True;
      *(s->strm->next_out) = s->zbits[s->state_out_pos];
      s->state_out_pos++;
      s->strm->avail_out--;
      s->strm->next_out++;
      s->strm->total_out_lo32++;
      if (s->strm->total_out_lo32 == 0) s->strm->total_out_hi32++;
   }

   return progress_out;
}

// 0x0000000140B644E0
Bool handle_compress ( bz_stream* strm )
{
   Bool progress_in  = False;
   Bool progress_out = False;
   EState* s = (EState*)strm->state;

   while (True) {

      if (s->state == BZ_S_OUTPUT) {
         progress_out |= copy_output_until_stop ( s );
         if (s->state_out_pos < s->numZ) break;
         if (s->mode == BZ_M_FINISHING &&
             s->avail_in_expect == 0 &&
             isempty_RL(s)) break;
         prepare_new_block ( s );
         s->state = BZ_S_INPUT;
         if (s->mode == BZ_M_FLUSHING &&
             s->avail_in_expect == 0 &&
             isempty_RL(s)) break;
      }

      if (s->state == BZ_S_INPUT) {
         progress_in |= copy_input_until_stop ( s );
         if (s->mode != BZ_M_RUNNING && s->avail_in_expect == 0) {
            flush_RL ( s );
            BZ2_compressBlock ( s, (Bool)(s->mode == BZ_M_FINISHING) );
            s->state = BZ_S_OUTPUT;
         }
         else
         if (s->nblock >= s->nblockMAX) {
            BZ2_compressBlock ( s, False );
            s->state = BZ_S_OUTPUT;
         }
         else
         if (s->strm->avail_in == 0) {
            break;
         }
      }

   }

   return progress_in || progress_out;
}
