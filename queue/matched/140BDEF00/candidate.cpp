// iblis: lang:c
/* bzip2 compress.c: copy_input_until_stop, with add_pair_to_block. */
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
} bz_stream;
typedef struct
{
    bz_stream* strm;                        /* 0x00 */
    Int32 mode;                             /* 0x08 */
    Int32 state;                            /* 0x0C */
    UInt32 avail_in_expect;                 /* 0x10 */
    char aUnk14[0x2C];
    UChar* block;                           /* 0x40 */
    char aUnk48[0x14];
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
} EState;

extern const UInt32 g_00000001416B0280[256];   // 0x00000001416B0280
/* BZ2_crc32Table */

#define BZ_UPDATE_CRC(crcVar,cha) \
{ \
   crcVar = (crcVar << 8) ^ g_00000001416B0280[(crcVar >> 24) ^ ((UChar)cha)]; \
}

// 0x0000000140BDEDD0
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

// 0x0000000140BDEF00
Bool copy_input_until_stop ( EState* s )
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
