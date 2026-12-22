// mp_div_2 from the published source of LibTomMath 1.1.0 (bn_mp_div_2.c).
// It is LibTomMath's own code, not a reconstruction. LibTomMath is in the public domain.

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define MP_OKAY       0
#define DIGIT_BIT            28
#define MP_ZPOS       0

typedef unsigned int uint32_t;
typedef uint32_t mp_digit;
typedef struct
{
  int used, alloc, sign;        /* 0x000 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
  mp_digit *dp;                 /* 0x010 */
} mp_int;

// mp_grow
int sub_00000001414D2B40 (mp_int * a, int size);   // 0x00000001414D2B40

static void mp_clamp (mp_int * a)
{
  /* decrease used while the most significant digit is
   * zero.
   */
  while ((a->used > 0) && (a->dp[a->used - 1] == 0)) {
    --(a->used);
  }

  /* reset the sign flag if used == 0 */
  if (a->used == 0) {
    a->sign = MP_ZPOS;
  }
}

// 0x00000001414DC000
int sub_00000001414DC000(mp_int * a, mp_int * b)
{
  int     x, res, oldused;

  /* copy */
  if (b->alloc < a->used) {
    if ((res = sub_00000001414D2B40 (b, a->used)) != MP_OKAY) {
      return res;
    }
  }

  oldused = b->used;
  b->used = a->used;
  {
    mp_digit r, rr, *tmpa, *tmpb;

    /* source alias */
    tmpa = a->dp + b->used - 1;

    /* dest alias */
    tmpb = b->dp + b->used - 1;

    /* carry */
    r = 0;
    for (x = b->used - 1; x >= 0; x--) {
      /* get the carry for the next iteration */
      rr = *tmpa & 1;

      /* shift the current digit, add in carry and store */
      *tmpb-- = (*tmpa-- >> 1) | (r << (DIGIT_BIT - 1));

      /* forward carry to next iteration */
      r = rr;
    }

    /* zero excess digits */
    tmpb = b->dp + b->used;
    for (x = b->used; x < oldused; x++) {
      *tmpb++ = 0;
    }
  }
  b->sign = a->sign;
  mp_clamp (b);
  return MP_OKAY;
}
