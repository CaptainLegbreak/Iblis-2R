// iblis: lang:c
/* bzip2 bzlib.c: BZ2_bzBuffToBuffCompress, with BZ2_bzCompress and BZ2_bzCompressEnd compiled into it. */
typedef unsigned char UChar;
typedef int Int32;
typedef unsigned int UInt32;
typedef unsigned char Bool;
#define True ((Bool)1)
#define False ((Bool)0)
#define NULL 0

#define BZ_RUN               0
#define BZ_FLUSH             1
#define BZ_FINISH            2
#define BZ_OK                0
#define BZ_RUN_OK            1
#define BZ_FLUSH_OK          2
#define BZ_FINISH_OK         3
#define BZ_STREAM_END        4
#define BZ_SEQUENCE_ERROR    (-1)
#define BZ_PARAM_ERROR       (-2)
#define BZ_OUTBUFF_FULL      (-8)
#define BZ_M_IDLE      1
#define BZ_M_RUNNING   2
#define BZ_M_FLUSHING  3
#define BZ_M_FINISHING 4
#define BZFREE(ppp)  (strm->bzfree)(strm->opaque,(ppp))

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
    void* (*bzalloc)(void*, int, int);      /* 0x38 */
    void (*bzfree)(void*, void*);           /* 0x40 */
    void* opaque;                           /* 0x48 */
} bz_stream;
typedef struct
{
    bz_stream* strm;                        /* 0x00 */
    Int32 mode;                             /* 0x08 */
    Int32 state;                            /* 0x0C */
    UInt32 avail_in_expect;                 /* 0x10 */
    UInt32* arr1;                           /* 0x18 */
    UInt32* arr2;                           /* 0x20 */
    UInt32* ftab;                           /* 0x28 */
    char aUnk30[0x2C];
    UInt32 state_in_ch;                     /* 0x5C */
    Int32 state_in_len;                     /* 0x60 */
    char aUnk64[0x10];
    Int32 numZ;                             /* 0x74 */
    Int32 state_out_pos;                    /* 0x78 */
} EState;

Bool handle_compress(bz_stream* strm);   // 0x0000000140B644E0
int sub_0000000140B63FE0(bz_stream* strm, int blockSize100k, int verbosity, int workFactor);   // 0x0000000140B63FE0

static __forceinline Bool isempty_RL ( EState* s )
{
   if (s->state_in_ch < 256 && s->state_in_len > 0)
      return False; else
      return True;
}

static __forceinline int BZ2_bzCompress ( bz_stream *strm, int action )
{
   Bool progress;
   EState* s;
   if (strm == NULL) return BZ_PARAM_ERROR;
   s = (EState*)strm->state;
   if (s == NULL) return BZ_PARAM_ERROR;
   if (s->strm != strm) return BZ_PARAM_ERROR;

   preswitch:
   switch (s->mode) {

      case BZ_M_IDLE:
         return BZ_SEQUENCE_ERROR;

      case BZ_M_RUNNING:
         if (action == BZ_RUN) {
            progress = handle_compress ( strm );
            return progress ? BZ_RUN_OK : BZ_PARAM_ERROR;
         }
         else
         if (action == BZ_FLUSH) {
            s->avail_in_expect = strm->avail_in;
            s->mode = BZ_M_FLUSHING;
            goto preswitch;
         }
         else
         if (action == BZ_FINISH) {
            s->avail_in_expect = strm->avail_in;
            s->mode = BZ_M_FINISHING;
            goto preswitch;
         }
         else 
            return BZ_PARAM_ERROR;

      case BZ_M_FLUSHING:
         if (action != BZ_FLUSH) return BZ_SEQUENCE_ERROR;
         if (s->avail_in_expect != s->strm->avail_in) 
            return BZ_SEQUENCE_ERROR;
         progress = handle_compress ( strm );
         if (s->avail_in_expect > 0 || !isempty_RL(s) ||
             s->state_out_pos < s->numZ) return BZ_FLUSH_OK;
         s->mode = BZ_M_RUNNING;
         return BZ_RUN_OK;

      case BZ_M_FINISHING:
         if (action != BZ_FINISH) return BZ_SEQUENCE_ERROR;
         if (s->avail_in_expect != s->strm->avail_in) 
            return BZ_SEQUENCE_ERROR;
         progress = handle_compress ( strm );
         if (!progress) return BZ_SEQUENCE_ERROR;
         if (s->avail_in_expect > 0 || !isempty_RL(s) ||
             s->state_out_pos < s->numZ) return BZ_FINISH_OK;
         s->mode = BZ_M_IDLE;
         return BZ_STREAM_END;
   }
   return BZ_OK; /*--not reached--*/
}

static __forceinline int BZ2_bzCompressEnd  ( bz_stream *strm )
{
   EState* s;
   if (strm == NULL) return BZ_PARAM_ERROR;
   s = (EState*)strm->state;
   if (s == NULL) return BZ_PARAM_ERROR;
   if (s->strm != strm) return BZ_PARAM_ERROR;

   if (s->arr1 != NULL) BZFREE(s->arr1);
   if (s->arr2 != NULL) BZFREE(s->arr2);
   if (s->ftab != NULL) BZFREE(s->ftab);
   BZFREE(strm->state);

   strm->state = NULL;   

   return BZ_OK;
}

// 0x0000000140B653E0
int sub_0000000140B653E0(char* dest, unsigned int* destLen, char* source, unsigned int sourceLen, int blockSize100k, int verbosity, int workFactor)
{
   bz_stream strm;
   int ret;

   if (dest == NULL || destLen == NULL || source == NULL)
      return BZ_PARAM_ERROR;

   strm.bzalloc = NULL;
   strm.bzfree = NULL;
   strm.opaque = NULL;
   /* bzip2 passes blockSize100k, verbosity and workFactor on; the one caller's 9, 0 and 30 are compiled into the original,
      where BZ2_bzCompressInit no longer reads the first two (a 0 stands in for them) */
   ret = sub_0000000140B63FE0( &strm, 0, 0, 30 );
   if (ret != BZ_OK) return ret;

   strm.next_in = source;
   strm.next_out = dest;
   strm.avail_in = sourceLen;
   strm.avail_out = *destLen;

   ret = BZ2_bzCompress ( &strm, BZ_FINISH );
   if (ret == BZ_FINISH_OK) goto output_overflow;
   if (ret != BZ_STREAM_END) goto errhandler;

   /* normal termination */
   *destLen -= strm.avail_out;   
   BZ2_bzCompressEnd ( &strm );
   return BZ_OK;

   output_overflow:
   BZ2_bzCompressEnd ( &strm );
   return BZ_OUTBUFF_FULL;

   errhandler:
   BZ2_bzCompressEnd ( &strm );
   return ret;
}
