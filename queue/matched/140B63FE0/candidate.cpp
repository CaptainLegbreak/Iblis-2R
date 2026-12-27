// iblis: lang:c
/* bzip2 (published source): BZ2_bzCompressInit, with the types and macros it uses. */
#define BZ_RAND_DECLS                          \
   Int32 rNToGo;                               \
   Int32 rTPos
#define BZ_MAX_ALPHA_SIZE 258
#define BZ_G_SIZE   50
#define BZ_MAX_SELECTORS (2 + (900000 / BZ_G_SIZE))
#define BZ_N_GROUPS 6
#define BZ_INITIALISE_CRC(crcVar)              \
{                                              \
   crcVar = 0xffffffffL;                       \
}
#define False ((Bool)0)
#define BZ_CONFIG_ERROR      (-9)
#define NULL 0
#define BZ_PARAM_ERROR       (-2)
#define BZALLOC(nnn) (strm->bzalloc)(strm->opaque,(nnn),1)
#define BZ_MEM_ERROR         (-3)
#define BZ_N_RADIX 2
#define BZ_N_QSORT 12
#define BZ_N_SHELL 18
#define BZ_N_OVERSHOOT (BZ_N_RADIX + BZ_N_QSORT + BZ_N_SHELL + 2)
#define BZFREE(ppp)  (strm->bzfree)(strm->opaque,(ppp))
#define BZ_S_INPUT     2
#define BZ_M_RUNNING   2
#define BZ_OK                0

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

void* sub_0000000140B63FA0(void* opaque, Int32 items, Int32 size);   // 0x0000000140B63FA0
// iblis: differs the allocated block is what the callback returns
void sub_0000000140B63FB0(void* opaque, void* addr);   // 0x0000000140B63FB0
#define default_bzalloc sub_0000000140B63FA0
#define default_bzfree sub_0000000140B63FB0

static __forceinline int bz_config_ok(void)
{
   if (sizeof(int)   != 4) return 0;
   if (sizeof(short) != 2) return 0;
   if (sizeof(char)  != 1) return 0;
   return 1;
}

static __forceinline void prepare_new_block(EState* s)
{
   Int32 i;
   s->nblock = 0;
   s->numZ = 0;
   s->state_out_pos = 0;
   BZ_INITIALISE_CRC ( s->blockCRC );
   for (i = 0; i < 256; i++) s->inUse[i] = False;
   s->blockNo++;
}

static __forceinline void init_RL(EState* s)
{
   s->state_in_ch  = 256;
   s->state_in_len = 0;
}

// 0x0000000140B63FE0
int sub_0000000140B63FE0(bz_stream* strm, int blockSize100k, int verbosity, int workFactor)
{
   Int32   n;
   EState* s;

   blockSize100k = 9;
   verbosity = 0;

   if (!bz_config_ok()) return BZ_CONFIG_ERROR;

   if (strm == NULL ||
       blockSize100k < 1 || blockSize100k > 9 ||
       workFactor < 0 || workFactor > 250)
     return BZ_PARAM_ERROR;

   if (workFactor == 0) workFactor = 30;
   if (strm->bzalloc == NULL) strm->bzalloc = default_bzalloc;
   if (strm->bzfree == NULL) strm->bzfree = default_bzfree;

   s = BZALLOC( sizeof(EState) );
   if (s == NULL) return BZ_MEM_ERROR;
   s->strm = strm;

   s->arr1 = NULL;
   s->arr2 = NULL;
   s->ftab = NULL;

   n       = 100000 * blockSize100k;
   s->arr1 = BZALLOC( n                  * sizeof(UInt32) );
   s->arr2 = BZALLOC( (n+BZ_N_OVERSHOOT) * sizeof(UInt32) );
   s->ftab = BZALLOC( 65537              * sizeof(UInt32) );

   if (s->arr1 == NULL || s->arr2 == NULL || s->ftab == NULL) {
      if (s->arr1 != NULL) BZFREE(s->arr1);
      if (s->arr2 != NULL) BZFREE(s->arr2);
      if (s->ftab != NULL) BZFREE(s->ftab);
      if (s       != NULL) BZFREE(s);
      return BZ_MEM_ERROR;
   }

   s->blockNo           = 0;
   s->state             = BZ_S_INPUT;
   s->mode              = BZ_M_RUNNING;
   s->combinedCRC       = 0;
   s->blockSize100k     = blockSize100k;
   s->nblockMAX         = 100000 * blockSize100k - 19;
   s->verbosity         = verbosity;
   s->workFactor        = workFactor;

   s->block             = (UChar*)s->arr2;
   s->mtfv              = (UInt16*)s->arr1;
   s->zbits             = NULL;
   s->ptr               = (UInt32*)s->arr1;

   strm->state          = s;
   strm->total_in_lo32  = 0;
   strm->total_in_hi32  = 0;
   strm->total_out_lo32 = 0;
   strm->total_out_hi32 = 0;
   init_RL ( s );
   prepare_new_block ( s );
   return BZ_OK;
}
