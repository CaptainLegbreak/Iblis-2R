// mp_reduce from the published source of LibTomMath 1.1.0 (bn_mp_reduce.c, bn_mp_clear.c, bn_mp_init_copy.c, bn_mp_zero.c, bn_mp_rshd.c, bn_mp_mul.c, bn_mp_cmp_mag.c, bn_mp_sub.c, bn_mp_cmp_d.c, bn_mp_set.c, bn_mp_lshd.c, bn_mp_add.c).
// It is LibTomMath's own code, not a reconstruction. LibTomMath is in the public domain.

#define MP_OKAY       0
#define NULL  0
#define XFREE     free
#define MP_ZPOS       0
#define DIGIT_BIT 28
#define MP_NEG        1
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
#define CHAR_BIT 8
#define MP_WARRAY               (1u << (((sizeof(mp_word) * CHAR_BIT) - (2 * DIGIT_BIT)) + 1))
#define s_mp_mul(a, b, c) sub_00000001414D7790(a, b, c, (a)->used + (b)->used + 1)
#define MP_GT         1
#define MP_LT        -1
#define MP_EQ         0
#define MP_MASK          ((((mp_digit)1)<<((mp_digit)DIGIT_BIT))-((mp_digit)1))
#define MP_YES        1
#define MP_NO         0
#define mp_iszero(a) (((a)->used == 0) ? MP_YES : MP_NO)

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

// mp_grow
int sub_00000001414D2B40(mp_int *a, int size);   // 0x00000001414D2B40
// mp_cmp
int sub_00000001414D2BE0(const mp_int *a, const mp_int *b);   // 0x00000001414D2BE0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_init_size
int sub_00000001414D2E20(mp_int *a, int size);   // 0x00000001414D2E20
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_copy
int sub_00000001414D34A0(const mp_int *a, mp_int *b);   // 0x00000001414D34A0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_sub
int sub_00000001414D4CA0(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D4CA0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_add
int sub_00000001414D4E10(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D4E10
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_mul_digs
int sub_00000001414D7790(const mp_int *a, const mp_int *b, mp_int *c, int digs);   // 0x00000001414D7790
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_toom_mul
int sub_00000001414D7970(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D7970
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_karatsuba_mul
int sub_00000001414D9DC0(const mp_int *a, const mp_int *b, mp_int *c);   // 0x00000001414D9DC0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// fast_s_mp_mul_digs
int sub_00000001414DA610(const mp_int *a, const mp_int *b, mp_int *c, int digs);   // 0x00000001414DA610
// mp_mod_2d
int sub_00000001414DC1E0(const mp_int *a, int b, mp_int *c);   // 0x00000001414DC1E0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// s_mp_mul_high_digs
int sub_00000001414DD780(const mp_int *a, const mp_int *b, mp_int *c, int digs);   // 0x00000001414DD780
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// memset
void* memset(void*, int, size_t);   // 0x0000000141571240
// free
void free(void*);   // 0x000000014157AA04
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same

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

static __forceinline int mp_init_copy(mp_int *a, const mp_int *b)
{
   int     res;

   if ((res = sub_00000001414D2E20(a, b->used)) != MP_OKAY) {
      return res;
   }

   if ((res = sub_00000001414D34A0(b, a)) != MP_OKAY) {
      mp_clear(a);
   }

   return res;
}

static __forceinline void mp_zero(mp_int *a)
{
   int       n;
   mp_digit *tmp;

   a->sign = MP_ZPOS;
   a->used = 0;

   tmp = a->dp;
   for (n = 0; n < a->alloc; n++) {
      *tmp++ = 0;
   }
}

static __forceinline void mp_rshd(mp_int *a, int b)
{
   int     x;

   /* if b <= 0 then ignore it */
   if (b <= 0) {
      return;
   }

   /* if b > used then simply zero it and return */
   if (a->used <= b) {
      mp_zero(a);
      return;
   }

   {
      mp_digit *bottom, *top;

      /* shift the digits down */

      /* bottom */
      bottom = a->dp;

      /* top [offset into digits] */
      top = a->dp + b;

      /* this is implemented as a sliding window where
       * the window is b-digits long and digits from
       * the top of the window are copied to the bottom
       *
       * e.g.

       b-2 | b-1 | b0 | b1 | b2 | ... | bb |   ---->
                   /\                   |      ---->
                    \-------------------/      ---->
       */
      for (x = 0; x < (a->used - b); x++) {
         *bottom++ = *top++;
      }

      /* zero the top digits */
      for (; x < a->used; x++) {
         *bottom++ = 0;
      }
   }

   /* remove excess digits */
   a->used -= b;
}

static __forceinline int mp_mul(const mp_int *a, const mp_int *b, mp_int *c)
{
   int     res, neg;
   neg = (a->sign == b->sign) ? MP_ZPOS : MP_NEG;

   /* use Toom-Cook? */
   if (MIN(a->used, b->used) >= TOOM_MUL_CUTOFF) {
      res = sub_00000001414D7970(a, b, c);
   } else
      /* use Karatsuba? */
      if (MIN(a->used, b->used) >= KARATSUBA_MUL_CUTOFF) {
         res = sub_00000001414D9DC0(a, b, c);
      } else
      {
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
            res = sub_00000001414DA610(a, b, c, digs);
         } else
         {
            res = s_mp_mul(a, b, c); /* uses sub_00000001414D7790 */
         }
      }
   c->sign = (c->used > 0) ? neg : MP_ZPOS;
   return res;
}

static __forceinline int mp_cmp_mag(const mp_int *a, const mp_int *b)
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

static __forceinline int mp_sub(const mp_int *a, const mp_int *b, mp_int *c)
{
   int     sa, sb, res;

   sa = a->sign;
   sb = b->sign;

   if (sa != sb) {
      /* subtract a negative from a positive, OR */
      /* subtract a positive from a negative. */
      /* In either case, ADD their magnitudes, */
      /* and use the sign of the first number. */
      c->sign = sa;
      res = sub_00000001414D4E10(a, b, c);
   } else {
      /* subtract a positive from a positive, OR */
      /* subtract a negative from a negative. */
      /* First, take the difference between their */
      /* magnitudes, then... */
      if (mp_cmp_mag(a, b) != MP_LT) {
         /* Copy the sign from the first */
         c->sign = sa;
         /* The first has a larger or equal magnitude */
         res = sub_00000001414D4CA0(a, b, c);
      } else {
         /* The result has the *opposite* sign from */
         /* the first number. */
         c->sign = (sa == MP_ZPOS) ? MP_NEG : MP_ZPOS;
         /* The second has a larger magnitude */
         res = sub_00000001414D4CA0(b, a, c);
      }
   }
   return res;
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

static __forceinline void mp_set(mp_int *a, mp_digit b)
{
   mp_zero(a);
   a->dp[0] = b & MP_MASK;
   a->used  = (a->dp[0] != 0u) ? 1 : 0;
}

static __forceinline int mp_lshd(mp_int *a, int b)
{
   int     x, res;

   /* if its less than zero return */
   if (b <= 0) {
      return MP_OKAY;
   }
   /* no need to shift 0 around */
   if (mp_iszero(a) == MP_YES) {
      return MP_OKAY;
   }

   /* grow to fit the new digits */
   if (a->alloc < (a->used + b)) {
      if ((res = sub_00000001414D2B40(a, a->used + b)) != MP_OKAY) {
         return res;
      }
   }

   {
      mp_digit *top, *bottom;

      /* increment the used by the shift amount then copy upwards */
      a->used += b;

      /* top */
      top = a->dp + a->used - 1;

      /* base */
      bottom = (a->dp + a->used - 1) - b;

      /* much like mp_rshd this is implemented using a sliding window
       * except the window goes the otherway around.  Copying from
       * the bottom to the top.  see bn_mp_rshd.c for more info.
       */
      for (x = a->used - 1; x >= b; x--) {
         *top-- = *bottom--;
      }

      /* zero the lower digits */
      top = a->dp;
      for (x = 0; x < b; x++) {
         *top++ = 0;
      }
   }
   return MP_OKAY;
}

static __forceinline int mp_add(const mp_int *a, const mp_int *b, mp_int *c)
{
   int     sa, sb, res;

   /* get sign of both inputs */
   sa = a->sign;
   sb = b->sign;

   /* handle two cases, not four */
   if (sa == sb) {
      /* both positive or both negative */
      /* add their magnitudes, copy the sign */
      c->sign = sa;
      res = sub_00000001414D4E10(a, b, c);
   } else {
      /* one positive, the other negative */
      /* subtract the one with the greater magnitude from */
      /* the one of the lesser magnitude.  The result gets */
      /* the sign of the one with the greater magnitude. */
      if (mp_cmp_mag(a, b) == MP_LT) {
         c->sign = sb;
         res = sub_00000001414D4CA0(b, a, c);
      } else {
         c->sign = sa;
         res = sub_00000001414D4CA0(a, b, c);
      }
   }
   return res;
}

// 0x00000001414DD1B0
int sub_00000001414DD1B0(mp_int *x, const mp_int *m, const mp_int *mu)
{
   mp_int  q;
   int     res, um = m->used;

   /* q = x */
   if ((res = mp_init_copy(&q, x)) != MP_OKAY) {
      return res;
   }

   /* q1 = x / b**(k-1)  */
   mp_rshd(&q, um - 1);

   /* according to HAC this optimization is ok */
   if ((mp_digit)um > ((mp_digit)1 << (DIGIT_BIT - 1))) {
      if ((res = mp_mul(&q, mu, &q)) != MP_OKAY) {
         goto CLEANUP;
      }
   } else {
      if ((res = sub_00000001414DD780(&q, mu, &q, um)) != MP_OKAY) {
         goto CLEANUP;
      }
   }

   /* q3 = q2 / b**(k+1) */
   mp_rshd(&q, um + 1);

   /* x = x mod b**(k+1), quick (no division) */
   if ((res = sub_00000001414DC1E0(x, DIGIT_BIT * (um + 1), x)) != MP_OKAY) {
      goto CLEANUP;
   }

   /* q = q * m mod b**(k+1), quick (no division) */
   if ((res = sub_00000001414D7790(&q, m, &q, um + 1)) != MP_OKAY) {
      goto CLEANUP;
   }

   /* x = x - q */
   if ((res = mp_sub(x, &q, x)) != MP_OKAY) {
      goto CLEANUP;
   }

   /* If x < 0, add b**(k+1) to it */
   if (mp_cmp_d(x, 0uL) == MP_LT) {
      mp_set(&q, 1uL);
      if ((res = mp_lshd(&q, um + 1)) != MP_OKAY)
         goto CLEANUP;
      if ((res = mp_add(x, &q, x)) != MP_OKAY)
         goto CLEANUP;
   }

   /* Back off if it's too big */
   while (sub_00000001414D2BE0(x, m) != MP_LT) {
      if ((res = sub_00000001414D4CA0(x, m, x)) != MP_OKAY) {
         goto CLEANUP;
      }
   }

CLEANUP:
   mp_clear(&q);

   return res;
}
