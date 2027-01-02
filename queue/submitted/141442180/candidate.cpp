// The RSA public-key step: reads the signature as a little-endian number, refuses it when it is negative or not below the modulus,
// raises it to the public exponent and writes the block out. The LibTomMath 1.1.0 functions under it are the published source
// (public domain), with their bodies, because the compiler of the original saw them too and knew what they leave alone.

#define MP_OKAY       0
#define MP_MEM        -2
#define MP_VAL        -3
#define MP_ZPOS       0
#define MP_NEG        1
#define MP_LT        -1
#define MP_EQ         0
#define MP_GT         1
#define MP_YES        1
#define MP_NO         0
#define NULL  0
#define MP_PREC 32
#define DIGIT_BIT 28
#define OPT_CAST(x) (x *)
#define mp_iszero(a) (((a)->used == 0) ? MP_YES : MP_NO)
#define XMALLOC   sub_00000001414F7728
#define XFREE     free
#define XREALLOC  sub_00000001414E8150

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
int sub_0000000141444510(mp_int *a, int size);   // 0x0000000141444510
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_cmp
int sub_00000001414445B0(const mp_int *a, const mp_int *b);   // 0x00000001414445B0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_init_size
int sub_00000001414447F0(mp_int *a, int size);   // 0x00000001414447F0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_copy
int sub_0000000141444E70(const mp_int *a, mp_int *b);   // 0x0000000141444E70
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_div_2d
int sub_0000000141446520(const mp_int *a, int b, mp_int *c, mp_int *d);   // 0x0000000141446520
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_rshd
void sub_00000001414490B0(mp_int *a, int b);   // 0x00000001414490B0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_mod_2d
int sub_000000014144DBB0(const mp_int *a, int b, mp_int *c);   // 0x000000014144DBB0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// BigIntToLittleEndian
void sub_0000000141441E50(const mp_int *pNumber, unsigned char *pOut, size_t *pSize);   // 0x0000000141441E50
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// BigIntFromLittleEndian
void sub_0000000141441D90(mp_int *pNumber, const unsigned char *pData, size_t nSize);   // 0x0000000141441D90
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// mp_exptmod
int sub_00000001414448F0(const mp_int *G, const mp_int *X, const mp_int *P, mp_int *Y);   // 0x00000001414448F0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
extern "C" void* memset(void*, int, size_t);
#pragma intrinsic(memset)
// free
void free(void*);   // 0x00000001414E8158
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// malloc
void* sub_00000001414F7728(size_t);   // 0x00000001414F7728
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
// realloc
void* sub_00000001414E8150(void*, size_t);   // 0x00000001414E8150
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same

/* the library's number is kept in a plain buffer, so the class doesn't show the library to its users */
struct BigInt
{
   unsigned char aStorage[0x20];
   __forceinline mp_int *Get() { return (mp_int *)aStorage; }
   __forceinline const mp_int *Get() const { return (const mp_int *)aStorage; }
   explicit BigInt(size_t nBits);
   ~BigInt();
};
__forceinline void *operator new(size_t, void *p) { return p; }
struct RsaKey
{
   void *p00;             /* 0x00 */
   size_t nBytes;         /* 0x08 */
   BigInt tModulus;       /* 0x10 */
   BigInt tExponent;      /* 0x30 */
};
int sub_0000000141443230(mp_int *a);   // 0x0000000141443230
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
int sub_00000001414447F0(mp_int *a, int size);   // 0x00000001414447F0
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
void free(void*);   // 0x00000001414E8158
// iblis: differs LibTomMath 1.1.0 declares it with these types; the ABI is the same
static __forceinline void BigIntClear(mp_int *a)
{
   int i;

   /* only do anything if a hasn't been freed previously */
   if (a->dp != 0) {
      /* first zero the digits */
      for (i = 0; i < a->used; i++) {
         a->dp[i] = 0;
      }

      /* free ram */
      free(a->dp);

      /* reset members to make debugging easier */
      a->dp    = 0;
      a->alloc = a->used = 0;
      a->sign  = 0;
   }
}
__forceinline BigInt::BigInt(size_t nBits)
{
   mp_int *n = new (aStorage) mp_int();
   const size_t nDigits = (nBits + 28 - 1) / 28;
   if (nDigits > 0x7FFFFFFFu) {
      sub_0000000141443230(n);
   } else {
      sub_00000001414447F0(n, (int)nDigits);
   }
}
__forceinline BigInt::~BigInt() { BigIntClear(Get()); }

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

// mp_cmp
// 0x00000001414445B0
__declspec(noinline) int sub_00000001414445B0(const mp_int *a, const mp_int *b)
{
   /* compare based on sign */
   if (a->sign != b->sign) {
      if (a->sign == MP_NEG) {
         return MP_LT;
      } else {
         return MP_GT;
      }
   }

   /* compare digits */
   if (a->sign == MP_NEG) {
      /* if negative compare opposite direction */
      return mp_cmp_mag(b, a);
   } else {
      return mp_cmp_mag(a, b);
   }
}

// mp_init_size
// 0x00000001414447F0
__declspec(noinline) int sub_00000001414447F0(mp_int *a, int size)
{
   int x;

   /* pad size so there are always extra digits */
   size += (MP_PREC * 2) - (size % MP_PREC);

   /* alloc mem */
   a->dp = OPT_CAST(mp_digit) XMALLOC(sizeof(mp_digit) * (size_t)size);
   if (a->dp == NULL) {
      return MP_MEM;
   }

   /* set the members */
   a->used  = 0;
   a->alloc = size;
   a->sign  = MP_ZPOS;

   /* zero the digits */
   for (x = 0; x < size; x++) {
      a->dp[x] = 0;
   }

   return MP_OKAY;
}

// mp_grow
// 0x0000000141444510
__declspec(noinline) int sub_0000000141444510(mp_int *a, int size)
{
   int     i;
   mp_digit *tmp;

   /* if the alloc size is smaller alloc more ram */
   if (a->alloc < size) {
      /* ensure there are always at least MP_PREC digits extra on top */
      size += (MP_PREC * 2) - (size % MP_PREC);

      /* reallocate the array a->dp
       *
       * We store the return in a temporary variable
       * in case the operation failed we don't want
       * to overwrite the dp member of a.
       */
      tmp = OPT_CAST(mp_digit) XREALLOC(a->dp, (size_t)size * sizeof(mp_digit));
      if (tmp == NULL) {
         /* reallocation failed but "a" is still valid [can be freed] */
         return MP_MEM;
      }

      /* reallocation succeeded so set a->dp */
      a->dp = tmp;

      /* zero excess digits */
      i        = a->alloc;
      a->alloc = size;
      for (; i < a->alloc; i++) {
         a->dp[i] = 0;
      }
   }
   return MP_OKAY;
}

// mp_copy
// 0x0000000141444E70
__declspec(noinline) int sub_0000000141444E70(const mp_int *a, mp_int *b)
{
   int     res, n;

   /* if dst == src do nothing */
   if (a == b) {
      return MP_OKAY;
   }

   /* grow dest */
   if (b->alloc < a->used) {
      if ((res = sub_0000000141444510(b, a->used)) != MP_OKAY) {
         return res;
      }
   }

   /* zero b and copy the parameters over */
   {
      mp_digit *tmpa, *tmpb;

      /* pointer aliases */

      /* source */
      tmpa = a->dp;

      /* destination */
      tmpb = b->dp;

      /* copy all the digits */
      for (n = 0; n < a->used; n++) {
         *tmpb++ = *tmpa++;
      }

      /* clear high digits */
      for (; n < b->used; n++) {
         *tmpb++ = 0;
      }
   }

   /* copy used count and sign */
   b->used = a->used;
   b->sign = a->sign;
   return MP_OKAY;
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

static __forceinline int mp_init_copy(mp_int *a, const mp_int *b)
{
   int     res;

   if ((res = sub_00000001414447F0(a, b->used)) != MP_OKAY) {
      return res;
   }

   if ((res = sub_0000000141444E70(b, a)) != MP_OKAY) {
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

// mp_rshd
// 0x00000001414490B0
__declspec(noinline) void sub_00000001414490B0(mp_int *a, int b)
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

static __forceinline void mp_clamp(mp_int *a)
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

// mp_mod_2d
// 0x000000014144DBB0
__declspec(noinline) int sub_000000014144DBB0(const mp_int *a, int b, mp_int *c)
{
   int     x, res;

   /* if b is <= 0 then zero the int */
   if (b <= 0) {
      mp_zero(c);
      return MP_OKAY;
   }

   /* if the modulus is larger than the value than return */
   if (b >= (a->used * DIGIT_BIT)) {
      res = sub_0000000141444E70(a, c);
      return res;
   }

   /* copy */
   if ((res = sub_0000000141444E70(a, c)) != MP_OKAY) {
      return res;
   }

   /* zero digits above the last digit of the modulus */
   for (x = (b / DIGIT_BIT) + (((b % DIGIT_BIT) == 0) ? 0 : 1); x < c->used; x++) {
      c->dp[x] = 0;
   }
   /* clear the digit that is not completely outside/inside the modulus */
   c->dp[b / DIGIT_BIT] &=
      ((mp_digit)1 << (mp_digit)(b % DIGIT_BIT)) - (mp_digit)1;
   mp_clamp(c);
   return MP_OKAY;
}

// mp_div_2d
// 0x0000000141446520
__declspec(noinline) int sub_0000000141446520(const mp_int *a, int b, mp_int *c, mp_int *d)
{
   mp_digit D, r, rr;
   int     x, res;

   /* if the shift count is <= 0 then we do no work */
   if (b <= 0) {
      res = sub_0000000141444E70(a, c);
      if (d != NULL) {
         mp_zero(d);
      }
      return res;
   }

   /* copy */
   if ((res = sub_0000000141444E70(a, c)) != MP_OKAY) {
      return res;
   }
   /* 'a' should not be used after here - it might be the same as d */

   /* get the remainder */
   if (d != NULL) {
      if ((res = sub_000000014144DBB0(a, b, d)) != MP_OKAY) {
         return res;
      }
   }

   /* shift by as many digits in the bit count */
   if (b >= DIGIT_BIT) {
      sub_00000001414490B0(c, b / DIGIT_BIT);
   }

   /* shift any bit count < DIGIT_BIT */
   D = (mp_digit)(b % DIGIT_BIT);
   if (D != 0u) {
      mp_digit *tmpc, mask, shift;

      /* mask */
      mask = ((mp_digit)1 << D) - 1uL;

      /* shift for lsb */
      shift = (mp_digit)DIGIT_BIT - D;

      /* alias */
      tmpc = c->dp + (c->used - 1);

      /* carry */
      r = 0;
      for (x = c->used - 1; x >= 0; x--) {
         /* get the lower  bits of this word in a temp */
         rr = *tmpc & mask;

         /* shift the current word and mix in the carry bits from the previous word */
         *tmpc = (*tmpc >> D) | (r << shift);
         --tmpc;

         /* set the carry to the carry bits of the current word found above */
         r = rr;
      }
   }
   mp_clamp(c);
   return MP_OKAY;
}

static __forceinline void mp_exch(mp_int *a, mp_int *b)
{
   mp_int  t;

   t  = *a;
   *a = *b;
   *b = t;
}

static __forceinline int mp_div_3(const mp_int *a, mp_int *c, mp_digit *d)
{
   mp_int   q;
   mp_word  w, t;
   mp_digit b;
   int      res, ix;

   /* b = 2**DIGIT_BIT / 3 */
   b = ((mp_word)1 << (mp_word)DIGIT_BIT) / (mp_word)3;

   if ((res = sub_00000001414447F0(&q, a->used)) != MP_OKAY) {
      return res;
   }

   q.used = a->used;
   q.sign = a->sign;
   w = 0;
   for (ix = a->used - 1; ix >= 0; ix--) {
      w = (w << (mp_word)DIGIT_BIT) | (mp_word)a->dp[ix];

      if (w >= 3u) {
         /* multiply w by [1/3] */
         t = (w * (mp_word)b) >> (mp_word)DIGIT_BIT;

         /* now subtract 3 * [w/3] from w, to get the remainder */
         w -= t+t+t;

         /* fixup the remainder as required since
          * the optimization is not exact.
          */
         while (w >= 3u) {
            t += 1u;
            w -= 3u;
         }
      } else {
         t = 0;
      }
      q.dp[ix] = (mp_digit)t;
   }

   /* [optional] store the remainder */
   if (d != NULL) {
      *d = (mp_digit)w;
   }

   /* [optional] store the quotient */
   if (c != NULL) {
      mp_clamp(&q);
      mp_exch(&q, c);
   }
   mp_clear(&q);

   return res;
}

static __forceinline int s_is_power_of_two(mp_digit b, int *p)
{
   int x;

   /* fast return if no power of two */
   if ((b == 0u) || ((b & (b-1u)) != 0u)) {
      return 0;
   }

   for (x = 0; x < DIGIT_BIT; x++) {
      if (b == ((mp_digit)1<<(mp_digit)x)) {
         *p = x;
         return 1;
      }
   }
   return 0;
}

static __forceinline int mp_div_d(const mp_int *a, mp_digit b, mp_int *c, mp_digit *d)
{
   mp_int  q;
   mp_word w;
   mp_digit t;
   int     res, ix;

   /* cannot divide by zero */
   if (b == 0u) {
      return MP_VAL;
   }

   /* quick outs */
   if ((b == 1u) || (mp_iszero(a) == MP_YES)) {
      if (d != NULL) {
         *d = 0;
      }
      if (c != NULL) {
         return sub_0000000141444E70(a, c);
      }
      return MP_OKAY;
   }

   /* power of two ? */
   if (s_is_power_of_two(b, &ix) == 1) {
      if (d != NULL) {
         *d = a->dp[0] & (((mp_digit)1<<(mp_digit)ix) - 1uL);
      }
      if (c != NULL) {
         return sub_0000000141446520(a, ix, c, NULL);
      }
      return MP_OKAY;
   }

   /* three? */
   if (b == 3u) {
      return mp_div_3(a, c, d);
   }

   /* no easy answer [c'est la vie].  Just division */
   if ((res = sub_00000001414447F0(&q, a->used)) != MP_OKAY) {
      return res;
   }

   q.used = a->used;
   q.sign = a->sign;
   w = 0;
   for (ix = a->used - 1; ix >= 0; ix--) {
      w = (w << (mp_word)DIGIT_BIT) | (mp_word)a->dp[ix];

      if (w >= b) {
         t = (mp_digit)(w / b);
         w -= (mp_word)t * (mp_word)b;
      } else {
         t = 0;
      }
      q.dp[ix] = t;
   }

   if (d != NULL) {
      *d = (mp_digit)w;
   }

   if (c != NULL) {
      mp_clamp(&q);
      mp_exch(&q, c);
   }
   mp_clear(&q);

   return res;
}

// BigIntToLittleEndian
// 0x0000000141441E50
__declspec(noinline) void sub_0000000141441E50(const mp_int *pNumber, unsigned char *pOut, size_t *pSize)
{
   mp_int t;
   size_t i = 0;

   mp_init_copy(&t, pNumber);
   while ((mp_iszero(&t) == MP_NO) && (i < *pSize)) {
      mp_digit d;
      mp_div_d(&t, 256, &t, &d);
      *pOut++ = (unsigned char)d;
      ++i;
   }
   if (i < *pSize) {
      memset(pOut, 0, *pSize - i);
   }
   mp_clear(&t);
   *pSize = i;
}

// 0x0000000141442180
bool sub_0000000141442180(const RsaKey *pKey, const unsigned char *pSignature, unsigned char *pOut)
{
   const size_t nBytes = pKey->nBytes;
   BigInt t(nBytes * 8);

   sub_0000000141441D90(t.Get(), pSignature, nBytes);
   if ((t.Get()->sign == MP_NEG) || (sub_00000001414445B0(t.Get(), pKey->tModulus.Get()) >= 0)) {
      return false;
   }
   sub_00000001414448F0(t.Get(), pKey->tExponent.Get(), pKey->tModulus.Get(), t.Get());
   size_t nSize = pKey->nBytes;
   sub_0000000141441E50(t.Get(), pOut, &nSize);
   return true;
}
