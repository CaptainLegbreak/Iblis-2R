// zlib contrib/blast (PKWare DCL decompressor): bits().

[[noreturn]] void sub_000000014156F810(void* pEnv, int nValue);   // 0x000000014156F810
// iblis: differs the error jump (longjmp) never returns; the definition does not say so

typedef unsigned (*blast_in)(void* how, unsigned char** buf);

struct __declspec(align(16)) _JBTYPE_140BD7560
{
    unsigned long long Part[2];
};

struct state_140BD7560
{
    /* input state */
    blast_in infun;             /* input function provided by user */          // 0x00
    void* inhow;                /* opaque information passed to infun() */    // 0x08
    unsigned char* in;          /* next input location */                     // 0x10
    unsigned left;              /* available input at in */                   // 0x18
    int bitbuf;                 /* bit buffer */                              // 0x1C
    int bitcnt;                 /* number of bits in bit buffer */            // 0x20

    /* input limit error return state for bits() and decode() */
    _JBTYPE_140BD7560 env[16];                                                // 0x30
};

/*
 * Return need bits from the input stream.  This always leaves less than
 * eight bits in the buffer.  bits() works properly for need == 0.
 */
// 0x0000000140BD7560
int bits(state_140BD7560* s, int need)
{
    int val;            /* bit accumulator */

    /* load at least need bits into val */
    val = s->bitbuf;
    while (s->bitcnt < need) {
        if (s->left == 0) {
            s->left = s->infun(s->inhow, &(s->in));
            if (s->left == 0) sub_000000014156F810(s->env, 1);  /* out of input */
        }
        val |= (int)(*(s->in)++) << s->bitcnt;          /* load eight bits */
        s->left--;
        s->bitcnt += 8;
    }

    /* drop need bits and update buffer, always zero to seven bits left */
    s->bitbuf = val >> need;
    s->bitcnt -= need;

    /* return need bits, zero extended */
    return val & ((1 << need) - 1);
}
