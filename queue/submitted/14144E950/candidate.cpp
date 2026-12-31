// mp_reduce_2k_l from the published source of LibTomMath 1.1.0 (bn_mp_reduce_2k_l.c, bn_mp_count_bits.c, bn_mp_clear.c, bn_mp_mul.c, bn_mp_init.c).
// It is LibTomMath's own code, not a reconstruction. LibTomMath is in the public domain.

#define MP_OKAY       0
#define MP_MEM        -2
#define MP_ZPOS       0
#define MP_NEG        1
#define MP_LT        -1
#define NULL  0
#define MP_PREC 32
#define DIGIT_BIT 28
#define CHAR_BIT 8
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
#define OPT_CAST(x) (x *)
#define MP_WARRAY               (1u << (((sizeof(mp_word) * CHAR_BIT) - (2 * DIGIT_BIT)) + 1))
#define s_mp_mul(a, b, c) sub_0000000141449160(a, b, c, (a)->used + (b)->used + 1)
#define XMALLOC   sub_00000001414F7728
#define XFREE     free

static const int TOOM_MUL_CUTOFF = 350;
static const int KARATSUBA_MUL_CUTOFF = 80;

typedef unsigned __int64 size_t;
typedef unsigned int uint32_t;
typedef unsigned __int64 uint64_t;
typedef uint32_t mp_digit;
typedef uint64_t mp_word;
typedef struct
{
  int used, alloc, sign; /* 0x000 */
  mp_digit *dp;          /* 0x010 */
} mp_int;

// mp_div_2d
int sub_0000000141446520(const mp_int *a, int b, mp_int *c, mp_int *d);   // 0x0000000141446520
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_sub
int sub_0000000141446670(const mp_int *a, const mp_int *b, mp_int *c);   // 0x0000000141446670
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_cmp_mag
int sub_0000000141446790(const mp_int *a, const mp_int *b);   // 0x0000000141446790
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_add
int sub_00000001414467E0(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414467E0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_mul_digs
int sub_0000000141449160(const mp_int *a, const mp_int *b, mp_int *c, int digs);   // 0x0000000141449160
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_toom_mul
int sub_0000000141449340(const mp_int *a, const mp_int *b, mp_int *c);   // 0x0000000141449340
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_karatsuba_mul
int sub_000000014144B790(const mp_int *a, const mp_int *b, mp_int *c);   // 0x000000014144B790
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// fast_s_mp_mul_digs
int sub_000000014144BFE0(const mp_int *a, const mp_int *b, mp_int *c, int digs);   // 0x000000014144BFE0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// free
void free(void*);   // 0x00000001414E8158
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// malloc
void* sub_00000001414F7728(size_t);   // 0x00000001414F7728
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same

static __forceinline int mp_init(mp_int *a)
{
   int i;

   /* allocate memory required and clear it */
   a->dp = OPT_CAST(mp_digit) XMALLOC(sizeof(mp_digit) * (size_t)MP_PREC);
   if (a->dp == NULL) {
      return MP_MEM;
   }

   /* set the digits to zero */
   for (i = 0; i < MP_PREC; i++) {
      a->dp[i] = 0;
   }

   /* set the used to zero, allocated digits to the default precision
    * and sign to positive */
   a->used  = 0;
   a->alloc = MP_PREC;
   a->sign  = MP_ZPOS;

   return MP_OKAY;
}

static __forceinline int mp_mul(const mp_int *a, const mp_int *b, mp_int *c)
{
   int     res, neg;
   neg = (a->sign == b->sign) ? MP_ZPOS : MP_NEG;

   /* use Toom-Cook? */
   if (MIN(a->used, b->used) >= TOOM_MUL_CUTOFF) {
      res = sub_0000000141449340(a, b, c);
   } else
      /* use Karatsuba? */
      if (MIN(a->used, b->used) >= KARATSUBA_MUL_CUTOFF) {
         res = sub_000000014144B790(a, b, c);
      } else {
         /* can we use the fast multiplier?
          *
          * The fast multiplier can be used if the output will
          * have less than MP_WARRAY digits and the number of
          * digits won't affect carry propagation
          */
         int     digs = a->used + b->used + 1;

         if ((digs < (int)MP_WARRAY) &&
             (MIN(a->used, b->used) <=
              (int)(1u << (((size_t)CHAR_BIT * sizeof(mp_word)) - (2u * (size_t)DIGIT_BIT))))) {
            res = sub_000000014144BFE0(a, b, c, digs);
         } else {
            res = s_mp_mul(a, b, c); /* uses sub_0000000141449160 */
         }
      }
   c->sign = (c->used > 0) ? neg : MP_ZPOS;
   return res;
}

static __forceinline void mp_clear(mp_int *a)
{
   int i;

   /* only do anything if a hasn't been freed previously */
   if (a->dp != NULL) {
      /* first zero the digits */
      for (i = 0; i < a->used; i++) {
         a->dp[i] = 0;
      }

      /* free ram */
      XFREE(a->dp);

      /* reset members to make debugging easier */
      a->dp    = NULL;
      a->alloc = a->used = 0;
      a->sign  = MP_ZPOS;
   }
}

static __forceinline int mp_count_bits(const mp_int *a)
{
   int     r;
   mp_digit q;

   /* shortcut */
   if (a->used == 0) {
      return 0;
   }

   /* get number of digits and add that */
   r = (a->used - 1) * DIGIT_BIT;

   /* take the last digit and count the bits in it */
   q = a->dp[a->used - 1];
   while (q > (mp_digit)0) {
      ++r;
      q >>= (mp_digit)1;
   }
   return r;
}

// 0x000000014144E950
int sub_000000014144E950(mp_int *a, const mp_int *n, const mp_int *d)
{
   mp_int q;
   int    p, res;

   if ((res = mp_init(&q)) != MP_OKAY) {
      return res;
   }

   p = mp_count_bits(n);
top:
   /* q = a/2**p, a = a mod 2**p */
   if ((res = sub_0000000141446520(a, p, &q, a)) != MP_OKAY) {
      goto LBL_ERR;
   }

   /* q = q * d */
   if ((res = mp_mul(&q, d, &q)) != MP_OKAY) {
      goto LBL_ERR;
   }

   /* a = a + q */
   if ((res = sub_00000001414467E0(a, &q, a)) != MP_OKAY) {
      goto LBL_ERR;
   }

   if (sub_0000000141446790(a, n) != MP_LT) {
      if ((res = sub_0000000141446670(a, n, a)) != MP_OKAY) {
         goto LBL_ERR;
      }
      goto top;
   }

LBL_ERR:
   mp_clear(&q);
   return res;
}
