// mp_exptmod from the published source of LibTomMath 1.1.0 (bn_mp_exptmod.c, bn_mp_init.c, bn_mp_cmp_d.c, bn_mp_invmod.c, bn_mp_clear.c, bn_mp_abs.c, bn_mp_reduce_is_2k_l.c, bn_mp_dr_is_modulus.c, bn_mp_count_bits.c, bn_mp_reduce_is_2k.c).
// It is LibTomMath's own code, not a reconstruction. LibTomMath is in the public domain.

#define MP_NEG        1
#define MP_VAL        -3
#define OPT_CAST(x) (x *)
#define XMALLOC   sub_0000000141585E48
#define MP_PREC 32
#define NULL  0
#define MP_MEM        -2
#define MP_ZPOS       0
#define MP_OKAY       0
#define MP_LT        -1
#define MP_GT         1
#define MP_EQ         0
#define MP_YES        1
#define MP_NO         0
#define mp_isodd(a)  ((((a)->used > 0) && (((a)->dp[0] & 1u) == 1u)) ? MP_YES : MP_NO)
#define XFREE     free
#define DIGIT_BIT 28
#define MP_MASK          ((((mp_digit)1)<<((mp_digit)DIGIT_BIT))-((mp_digit)1))

typedef unsigned __int64 size_t;
typedef unsigned int uint32_t;
typedef uint32_t mp_digit;
typedef struct
{
  int used, alloc, sign; /* 0x000 */
  mp_digit *dp;          /* 0x010 */
} mp_int;

int sub_00000001414D2F20(const mp_int *G, const mp_int *X, const mp_int *P, mp_int *Y);   // 0x00000001414D2F20
// mp_copy
int sub_00000001414D34A0(const mp_int *a, mp_int *b);   // 0x00000001414D34A0
// iblis: differs LibTomMath 1.0.1 declares it with these types; the ABI is the same
// fast_mp_invmod
int sub_00000001414D3530(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D3530
// mp_invmod_slow
int sub_00000001414D3E10(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D3E10
// mp_exptmod_fast
int sub_00000001414DA7C0(const mp_int *G, const mp_int *X, const mp_int *P, mp_int *Y, int redmode);   // 0x00000001414DA7C0
// mp_clear_multi
void sub_00000001414DB3A0(mp_int *mp, ...);   // 0x00000001414DB3A0
// iblis: differs LibTomMath 1.0.1 declares it with these types; the ABI is the same
// s_mp_exptmod
int sub_00000001414DB430(const mp_int *G, const mp_int *X, const mp_int *P, mp_int *Y, int redmode);   // 0x00000001414DB430
// free
void free(void*);   // 0x000000014157AA04
// iblis: differs LibTomMath 1.0.1 declares it with these types; the ABI is the same
// malloc
void* sub_0000000141585E48(size_t);   // 0x0000000141585E48
// iblis: differs LibTomMath 1.0.1 declares it with these types; the ABI is the same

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

static __forceinline int mp_cmp_d(const mp_int *a, mp_digit b)
{
   /* compare based on sign */
   if (a->sign == MP_NEG) {
      return MP_LT;
   }

   /* compare based on magnitude */
   if (a->used > 1) {
      return MP_GT;
   }

   /* compare the only digit of a to b */
   if (a->dp[0] > b) {
      return MP_GT;
   } else if (a->dp[0] < b) {
      return MP_LT;
   } else {
      return MP_EQ;
   }
}

static __forceinline int mp_invmod(const mp_int *a, const mp_int *b, mp_int *c)
{
   /* b cannot be negative and has to be >1 */
   if ((b->sign == MP_NEG) || (mp_cmp_d(b, 1uL) != MP_GT)) {
      return MP_VAL;
   }

   /* if the modulus is odd we can use a faster routine instead */
   if ((mp_isodd(b) == MP_YES)) {
      return sub_00000001414D3530(a, b, c);
   }

   return sub_00000001414D3E10(a, b, c);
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

static __forceinline int mp_abs(const mp_int *a, mp_int *b)
{
   int     res;

   /* copy a to b */
   if (a != b) {
      if ((res = sub_00000001414D34A0(a, b)) != MP_OKAY) {
         return res;
      }
   }

   /* force the sign of b to positive */
   b->sign = MP_ZPOS;

   return MP_OKAY;
}

static __forceinline int mp_reduce_is_2k_l(const mp_int *a)
{
   int ix, iy;

   if (a->used == 0) {
      return MP_NO;
   } else if (a->used == 1) {
      return MP_YES;
   } else if (a->used > 1) {
      /* if more than half of the digits are -1 we're sold */
      for (iy = ix = 0; ix < a->used; ix++) {
         if (a->dp[ix] == MP_MASK) {
            ++iy;
         }
      }
      return (iy >= (a->used/2)) ? MP_YES : MP_NO;

   }
   return MP_NO;
}

static __forceinline int mp_dr_is_modulus(const mp_int *a)
{
   int ix;

   /* must be at least two digits */
   if (a->used < 2) {
      return 0;
   }

   /* must be of the form b**k - a [a <= b] so all
    * but the first digit must be equal to -1 (mod b).
    */
   for (ix = 1; ix < a->used; ix++) {
      if (a->dp[ix] != MP_MASK) {
         return 0;
      }
   }
   return 1;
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

static __forceinline int mp_reduce_is_2k(const mp_int *a)
{
   int ix, iy, iw;
   mp_digit iz;

   if (a->used == 0) {
      return MP_NO;
   } else if (a->used == 1) {
      return MP_YES;
   } else if (a->used > 1) {
      iy = mp_count_bits(a);
      iz = 1;
      iw = 1;

      /* Test every bit from the second digit up, must be 1 */
      for (ix = DIGIT_BIT; ix < iy; ix++) {
         if ((a->dp[iw] & iz) == 0u) {
            return MP_NO;
         }
         iz <<= 1;
         if (iz > (mp_digit)MP_MASK) {
            ++iw;
            iz = 1;
         }
      }
   }
   return MP_YES;
}

// 0x00000001414D2F20
int sub_00000001414D2F20(const mp_int *G, const mp_int *X, const mp_int *P, mp_int *Y)
{
   int dr;

   /* modulus P must be positive */
   if (P->sign == MP_NEG) {
      return MP_VAL;
   }

   /* if exponent X is negative we have to recurse */
   if (X->sign == MP_NEG) {
      mp_int tmpG, tmpX;
      int err;

      /* first compute 1/G mod P */
      if ((err = mp_init(&tmpG)) != MP_OKAY) {
         return err;
      }
      if ((err = mp_invmod(G, P, &tmpG)) != MP_OKAY) {
         mp_clear(&tmpG);
         return err;
      }

      /* now get |X| */
      if ((err = mp_init(&tmpX)) != MP_OKAY) {
         mp_clear(&tmpG);
         return err;
      }
      if ((err = mp_abs(X, &tmpX)) != MP_OKAY) {
         sub_00000001414DB3A0(&tmpG, &tmpX, NULL);
         return err;
      }

      /* and now compute (1/G)**|X| instead of G**X [X < 0] */
      err = sub_00000001414D2F20(&tmpG, &tmpX, P, Y);
      sub_00000001414DB3A0(&tmpG, &tmpX, NULL);
      return err;
   }

   /* modified diminished radix reduction */
   if (mp_reduce_is_2k_l(P) == MP_YES) {
      return sub_00000001414DB430(G, X, P, Y, 1);
   }

   /* is it a DR modulus? */
   dr = mp_dr_is_modulus(P);

   /* if not, is it a unrestricted DR modulus? */
   if (dr == 0) {
      dr = mp_reduce_is_2k(P) << 1;
   }

   /* if the modulus is odd or dr != 0 use the montgomery method */
   if ((mp_isodd(P) == MP_YES) || (dr !=  0)) {
      return sub_00000001414DA7C0(G, X, P, Y, dr);
   } else {
      /* otherwise use the generic Barrett reduction technique */
      return sub_00000001414DB430(G, X, P, Y, 0);
   }
}
