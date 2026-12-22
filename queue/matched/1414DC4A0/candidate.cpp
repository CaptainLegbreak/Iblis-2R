// mp_montgomery_reduce from the published source of LibTomMath 1.1.0 (bn_mp_montgomery_reduce.c, bn_mp_clamp.c, bn_mp_cmp_mag.c).
// It is LibTomMath's own code, not a reconstruction. LibTomMath is in the public domain.

#define CHAR_BIT 8
#define DIGIT_BIT 28
#define MP_WARRAY               (1u << (((sizeof(mp_word) * CHAR_BIT) - (2 * DIGIT_BIT)) + 1))
#define MP_OKAY       0
#define MP_MASK          ((((mp_digit)1)<<((mp_digit)DIGIT_BIT))-((mp_digit)1))
#define MP_ZPOS       0
#define MP_GT         1
#define MP_LT        -1
#define MP_EQ         0

typedef unsigned __int64 size_t;
typedef unsigned int uint32_t;
typedef unsigned __int64 uint64_t;
typedef uint32_t mp_digit;
typedef uint64_t mp_word;
typedef struct
{
  int used, alloc, sign;        /* 0x000 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
  mp_digit *dp;                 /* 0x010 */
} mp_int;

// mp_grow
int sub_00000001414D2B40(mp_int *a, int size);   // 0x00000001414D2B40
// s_mp_sub
int sub_00000001414D4CA0(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D4CA0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_rshd
void sub_00000001414D76E0(mp_int *a, int b);   // 0x00000001414D76E0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// fast_mp_montgomery_reduce
int sub_00000001414DC660(mp_int *x, const mp_int *n, mp_digit rho);   // 0x00000001414DC660

static void mp_clamp(mp_int *a)
{
   /* decrease used while the most significant digit is
    * zero.
    */
   while ((a->used > 0) && (a->dp[a->used - 1] == 0u)) {
      --(a->used);
   }

   /* reset the sign flag if used == 0 */
   if (a->used == 0) {
      a->sign = MP_ZPOS;
   }
}

static int mp_cmp_mag(const mp_int *a, const mp_int *b)
{
   int     n;
   mp_digit *tmpa, *tmpb;

   /* compare based on # of non-zero digits */
   if (a->used > b->used) {
      return MP_GT;
   }

   if (a->used < b->used) {
      return MP_LT;
   }

   /* alias for a */
   tmpa = a->dp + (a->used - 1);

   /* alias for b */
   tmpb = b->dp + (a->used - 1);

   /* compare based on digits  */
   for (n = 0; n < a->used; ++n, --tmpa, --tmpb) {
      if (*tmpa > *tmpb) {
         return MP_GT;
      }

      if (*tmpa < *tmpb) {
         return MP_LT;
      }
   }
   return MP_EQ;
}

// 0x00000001414DC4A0
int sub_00000001414DC4A0(mp_int *x, const mp_int *n, mp_digit rho)
{
   int     ix, res, digs;
   mp_digit mu;

   /* can the fast reduction [comba] method be used?
    *
    * Note that unlike in mul you're safely allowed *less*
    * than the available columns [255 per default] since carries
    * are fixed up in the inner loop.
    */
   digs = (n->used * 2) + 1;
   if ((digs < (int)MP_WARRAY) &&
       (x->used <= (int)MP_WARRAY) &&
       (n->used <
        (int)(1u << (((size_t)CHAR_BIT * sizeof(mp_word)) - (2u * (size_t)DIGIT_BIT))))) {
      return sub_00000001414DC660(x, n, rho);
   }

   /* grow the input as required */
   if (x->alloc < digs) {
      if ((res = sub_00000001414D2B40(x, digs)) != MP_OKAY) {
         return res;
      }
   }
   x->used = digs;

   for (ix = 0; ix < n->used; ix++) {
      /* mu = ai * rho mod b
       *
       * The value of rho must be precalculated via
       * montgomery_setup() such that
       * it equals -1/n0 mod b this allows the
       * following inner loop to reduce the
       * input one digit at a time
       */
      mu = (mp_digit)(((mp_word)x->dp[ix] * (mp_word)rho) & MP_MASK);

      /* a = a + mu * m * b**i */
      {
         int iy;
         mp_digit *tmpn, *tmpx, u;
         mp_word r;

         /* alias for digits of the modulus */
         tmpn = n->dp;

         /* alias for the digits of x [the input] */
         tmpx = x->dp + ix;

         /* set the carry to zero */
         u = 0;

         /* Multiply and add in place */
         for (iy = 0; iy < n->used; iy++) {
            /* compute product and sum */
            r       = ((mp_word)mu * (mp_word)*tmpn++) +
                      (mp_word)u + (mp_word)*tmpx;

            /* get carry */
            u       = (mp_digit)(r >> (mp_word)DIGIT_BIT);

            /* fix digit */
            *tmpx++ = (mp_digit)(r & (mp_word)MP_MASK);
         }
         /* At this point the ix'th digit of x should be zero */

         /* propagate carries upwards as required*/
         while (u != 0u) {
            *tmpx   += u;
            u        = *tmpx >> DIGIT_BIT;
            *tmpx++ &= MP_MASK;
         }
      }
   }

   /* at this point the n.used'th least
    * significant digits of x are all zero
    * which means we can shift x to the
    * right by n.used digits and the
    * residue is unchanged.
    */

   /* x = x/b**n.used */
   mp_clamp(x);
   sub_00000001414D76E0(x, n->used);

   /* if x >= n then x = x - n */
   if (mp_cmp_mag(x, n) != MP_LT) {
      return sub_00000001414D4CA0(x, n, x);
   }

   return MP_OKAY;
}
