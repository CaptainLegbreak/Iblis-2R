// iblis: lang:c
/* zlib deflate.c: longest_match (the portable version, without UNALIGNED_OK). */
typedef unsigned char Byte;
typedef Byte Bytef;
typedef unsigned int uInt;
typedef unsigned short ush;
typedef ush Pos;
typedef Pos Posf;
typedef unsigned IPos;
#define FAR
#define register
#define MIN_MATCH 3
#define MAX_MATCH 258
#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)
#define MAX_DIST(s) ((s)->w_size-MIN_LOOKAHEAD)
#define NIL 0

typedef struct internal_state
{
    char aUnk00[0x44];
    uInt w_size;                    /* 0x44 */
    uInt w_bits;                    /* 0x48 */
    uInt w_mask;                    /* 0x4C */
    Bytef* window;                  /* 0x50 */
    unsigned long long window_size; /* 0x58 */
    Posf* prev;                     /* 0x60 */
    Posf* head;                     /* 0x68 */
    char aUnk70[0x24];
    uInt strstart;                  /* 0x94 */
    uInt match_start;               /* 0x98 */
    uInt lookahead;                 /* 0x9C */
    uInt prev_length;               /* 0xA0 */
    uInt max_chain_length;          /* 0xA4 */
    uInt max_lazy_match;            /* 0xA8 */
    int level;                      /* 0xAC */
    int strategy;                   /* 0xB0 */
    uInt good_match;                /* 0xB4 */
    int nice_match;                 /* 0xB8 */
} deflate_state;

// 0x0000000140B60010
uInt longest_match(deflate_state* s, IPos cur_match)
{
    unsigned chain_length = s->max_chain_length;/* max hash chain length */
    register Bytef *scan = s->window + s->strstart; /* current string */
    register Bytef *match;                      /* matched string */
    register int len;                           /* length of current match */
    int best_len = (int)s->prev_length;         /* best match length so far */
    int nice_match = s->nice_match;             /* stop if match long enough */
    IPos limit = s->strstart > (IPos)MAX_DIST(s) ?
        s->strstart - (IPos)MAX_DIST(s) : NIL;
    /* Stop when cur_match becomes <= limit. To simplify the code,
     * we prevent matches with the string of window index 0.
     */
    Posf *prev = s->prev;
    uInt wmask = s->w_mask;

    register Bytef *strend = s->window + s->strstart + MAX_MATCH;
    register Byte scan_end1  = scan[best_len - 1];
    register Byte scan_end   = scan[best_len];

    /* Do not waste too much time if we already have a good match: */
    if (s->prev_length >= s->good_match) {
        chain_length >>= 2;
    }
    /* Do not look for matches beyond the end of the input. */
    if ((uInt)nice_match > s->lookahead) nice_match = (int)s->lookahead;

    do {
        match = s->window + cur_match;

        if (match[best_len]   != scan_end  ||
            match[best_len - 1] != scan_end1 ||
            *match            != *scan     ||
            *++match          != scan[1])      continue;

        scan += 2, match++;

        do {
        } while (*++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 scan < strend);

        len = MAX_MATCH - (int)(strend - scan);
        scan = strend - MAX_MATCH;

        if (len > best_len) {
            s->match_start = cur_match;
            best_len = len;
            if (len >= nice_match) break;
            scan_end1  = scan[best_len - 1];
            scan_end   = scan[best_len];
        }
    } while ((cur_match = prev[cur_match & wmask]) > limit
             && --chain_length != 0);

    if ((uInt)best_len <= s->lookahead) return (uInt)best_len;
    return s->lookahead;
}
