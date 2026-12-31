// iblis: lang:c
/* bzip2 (published source): BZ2_compressBlock with BZ2_blockSort and the small output functions inlined, and the types and macros they use. */
#define BZ_RAND_DECLS                          \
   Int32 rNToGo;                               \
   Int32 rTPos
#define BZ_MAX_ALPHA_SIZE 258
#define BZ_G_SIZE   50
#define BZ_MAX_SELECTORS (2 + (900000 / BZ_G_SIZE))
#define BZ_N_GROUPS 6
#define BZ_N_OVERSHOOT 34
#define BZ_HDR_B 0x42
#define BZ_HDR_Z 0x5a
#define BZ_HDR_h 0x68
#define BZ_HDR_0 0x30
#define bsNEEDW(nz)                           \
{                                             \
   while (s->bsLive >= 8) {                   \
      s->zbits[s->numZ]                       \
         = (UChar)(s->bsBuff >> 24);          \
      s->numZ++;                              \
      s->bsBuff <<= 8;                        \
      s->bsLive -= 8;                         \
   }                                          \
}
#define BZ_FINALISE_CRC(crcVar)                \
{                                              \
   crcVar = ~(crcVar);                         \
}
#define AssertH(cond,errcode) \
   { if (!(cond)) BZ2_bz__AssertH__fail ( errcode ); }

typedef
   struct {
      char *next_in;
      unsigned int avail_in;
      unsigned int total_in_lo32;
      unsigned int total_in_hi32;
      char *next_out;
      unsigned int avail_out;
      unsigned int total_out_lo32;
      unsigned int total_out_hi32;
      void *state;
      void *(*bzalloc)(void *,int,int);
      void (*bzfree)(void *,void *);
      void *opaque;
   }
   bz_stream;
typedef int Int32;
typedef unsigned int UInt32;
typedef unsigned char UChar;
typedef unsigned short UInt16;
typedef unsigned char Bool;
typedef
   struct {
      bz_stream* strm;
      Int32    mode;
      Int32    state;
      UInt32   avail_in_expect;
      UInt32*  arr1;
      UInt32*  arr2;
      UInt32*  ftab;
      Int32    origPtr;
      UInt32*  ptr;
      UChar*   block;
      UInt16*  mtfv;
      UChar*   zbits;
      Int32    workFactor;
      UInt32   state_in_ch;
      Int32    state_in_len;
      BZ_RAND_DECLS;
      Int32    nblock;
      Int32    nblockMAX;
      Int32    numZ;
      Int32    state_out_pos;
      Int32    nInUse;
      Bool     inUse[256];
      UChar    unseqToSeq[256];
      UInt32   bsBuff;
      Int32    bsLive;
      UInt32   blockCRC;
      UInt32   combinedCRC;
      Int32    verbosity;
      Int32    blockNo;
      Int32    blockSize100k;
      Int32    nMTF;
      Int32    mtfFreq    [BZ_MAX_ALPHA_SIZE];
      UChar    selector   [BZ_MAX_SELECTORS];
      UChar    selectorMtf[BZ_MAX_SELECTORS];
      UChar    len     [BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];
      Int32    code    [BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];
      Int32    rfreq   [BZ_N_GROUPS][BZ_MAX_ALPHA_SIZE];
      UInt32   len_pack[BZ_MAX_ALPHA_SIZE][4];
   }
   EState;

__declspec(noreturn) void sub_0000000140AAD320();   // 0x0000000140AAD320
#define BZ2_bz__AssertH__fail(n) sub_0000000140AAD320()
void sub_0000000140B6E0A0(UInt32* ptr, UChar* block, UInt16* quadrant, UInt32* ftab, Int32 nblock, Int32 verb, Int32* budget);   // 0x0000000140B6E0A0
void sub_0000000140B6CBB0(UInt32* fmap, UInt32* eclass, UInt32* bhtab, Int32 nblock, Int32 verb);   // 0x0000000140B6CBB0
void sub_0000000140B682B0(EState* s, Int32 n, UInt32 v);   // 0x0000000140B682B0
// iblis: differs bzip2's EState, as in the published source; that unit names only the fields it uses
void sub_0000000140B68340(EState* s);   // 0x0000000140B68340
// iblis: differs bzip2's EState, as in the published source; that unit has made-up names
void sub_0000000140B685A0(EState* s);   // 0x0000000140B685A0

static __forceinline void BZ2_blockSort ( EState* s )
{
   UInt32* ptr    = s->ptr;
   UChar*  block  = s->block;
   UInt32* ftab   = s->ftab;
   Int32   nblock = s->nblock;
   Int32   verb   = s->verbosity;
   Int32   wfact  = s->workFactor;
   UInt16* quadrant;
   Int32   budget;
   Int32   budgetInit;
   Int32   i;

   if (nblock < 10000) {
      sub_0000000140B6CBB0 ( s->arr1, s->arr2, ftab, nblock, verb );
   } else {
      i = nblock+BZ_N_OVERSHOOT;
      if (i & 1) i++;
      quadrant = (UInt16*)(&(block[i]));
      if (wfact < 1  ) wfact = 1;
      if (wfact > 100) wfact = 100;
      budgetInit = nblock * ((wfact-1) / 3);
      budget = budgetInit;

      sub_0000000140B6E0A0 ( ptr, block, quadrant, ftab, nblock, verb, &budget );
      if (budget < 0) {
         sub_0000000140B6CBB0 ( s->arr1, s->arr2, ftab, nblock, verb );
      }
   }

   s->origPtr = -1;
   for (i = 0; i < s->nblock; i++)
      if (ptr[i] == 0)
         { s->origPtr = i; break; };

   AssertH( s->origPtr != -1, 1003 );
}

static __forceinline void BZ2_bsInitWrite ( EState* s )
{
   s->bsLive = 0;
   s->bsBuff = 0;
}

static __forceinline void bsFinishWrite ( EState* s )
{
   while (s->bsLive > 0) {
      s->zbits[s->numZ] = (UChar)(s->bsBuff >> 24);
      s->numZ++;
      s->bsBuff <<= 8;
      s->bsLive -= 8;
   }
}

static __forceinline void bsPutUInt32 ( EState* s, UInt32 u )
{
   sub_0000000140B682B0 ( s, 8, (u >> 24) & 0xffL );
   sub_0000000140B682B0 ( s, 8, (u >> 16) & 0xffL );
   sub_0000000140B682B0 ( s, 8, (u >>  8) & 0xffL );
   sub_0000000140B682B0 ( s, 8,  u        & 0xffL );
}

static __forceinline void bsPutUChar ( EState* s, UChar c )
{
   sub_0000000140B682B0( s, 8, (UInt32)c );
}

/* sub_0000000140B682B0 where the link inlined it. */
static __forceinline void bsW_1 ( EState* s, Int32 n, UInt32 v )
{
   bsNEEDW ( n );
   s->bsBuff |= (v << (32 - s->bsLive - n));
   s->bsLive += n;
}

// 0x0000000140B6BC30
void sub_0000000140B6BC30 ( EState* s, Bool is_last_block )
{
   if (s->nblock > 0) {

      BZ_FINALISE_CRC ( s->blockCRC );
      s->combinedCRC = (s->combinedCRC << 1) | (s->combinedCRC >> 31);
      s->combinedCRC ^= s->blockCRC;
      if (s->blockNo > 1) s->numZ = 0;

      BZ2_blockSort ( s );
   }

   s->zbits = (UChar*) (&((UChar*)s->arr2)[s->nblock]);

   if (s->blockNo == 1) {
      BZ2_bsInitWrite ( s );
      bsPutUChar ( s, BZ_HDR_B );
      bsPutUChar ( s, BZ_HDR_Z );
      bsPutUChar ( s, BZ_HDR_h );
      bsPutUChar ( s, (UChar)(BZ_HDR_0 + s->blockSize100k) );
   }

   if (s->nblock > 0) {

      bsPutUChar ( s, 0x31 ); bsPutUChar ( s, 0x41 );
      bsPutUChar ( s, 0x59 ); bsPutUChar ( s, 0x26 );
      bsPutUChar ( s, 0x53 ); bsPutUChar ( s, 0x59 );

      bsPutUInt32 ( s, s->blockCRC );

      bsW_1(s,1,0);

      sub_0000000140B682B0 ( s, 24, s->origPtr );
      sub_0000000140B68340 ( s );
      sub_0000000140B685A0 ( s );
   }


   if (is_last_block) {

      bsPutUChar ( s, 0x17 ); bsPutUChar ( s, 0x72 );
      bsPutUChar ( s, 0x45 ); bsPutUChar ( s, 0x38 );
      bsPutUChar ( s, 0x50 ); bsPutUChar ( s, 0x90 );
      bsPutUInt32 ( s, s->combinedCRC );
      bsFinishWrite ( s );
   }
}
