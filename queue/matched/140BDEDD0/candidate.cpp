// iblis: lang:c
/* bzip2 compress.c: add_pair_to_block. */
typedef unsigned char UChar;
typedef int Int32;
typedef unsigned int UInt32;
typedef unsigned char Bool;
#define True ((Bool)1)

typedef struct
{
    char aUnk00[0x40];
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
void add_pair_to_block ( EState* s )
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

