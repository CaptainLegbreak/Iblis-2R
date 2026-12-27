// iblis: lang:c
/* zlib deflate.c (1.2.8): deflate_slow, with the macros it uses from deflate.h. */
typedef unsigned char Byte;
typedef Byte Bytef;
typedef Byte uch;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned short ush;
typedef ush Pos;
typedef Pos Posf;
typedef unsigned IPos;
#define FAR
#define local static
#define MIN_MATCH 3
#define MAX_MATCH 258
#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)
#define MAX_DIST(s) ((s)->w_size-MIN_LOOKAHEAD)
#define NIL 0
#define TOO_FAR 4096
#define Z_NULL 0
#define Z_NO_FLUSH 0
#define Z_FINISH 4
#define Z_FILTERED 1
#define LITERALS 256
#define L_CODES 286
#define D_CODES 30
#define HEAP_SIZE (2*L_CODES+1)

typedef struct ct_data_s
{
    union
    {
        ush freq;
        ush code;
    } fc;
    union
    {
        ush dad;
        ush len;
    } dl;
} ct_data;
#define Freq fc.freq

typedef struct z_stream_s
{
    Bytef* next_in;                 /* 0x00 */
    uInt avail_in;                  /* 0x08 */
    uLong total_in;                 /* 0x0C */
    Bytef* next_out;                /* 0x10 */
    uInt avail_out;                 /* 0x18 */
    uLong total_out;                /* 0x1C */
} z_stream;

typedef struct internal_state
{
    z_stream* strm;                 /* 0x00 */
    char aUnk08[0x3C];
    uInt w_size;                    /* 0x44 */
    uInt w_bits;                    /* 0x48 */
    uInt w_mask;                    /* 0x4C */
    Bytef* window;                  /* 0x50 */
    unsigned long long window_size; /* 0x58 */
    Posf* prev;                     /* 0x60 */
    Posf* head;                     /* 0x68 */
    uInt ins_h;                     /* 0x70 */
    uInt hash_size;                 /* 0x74 */
    uInt hash_bits;                 /* 0x78 */
    uInt hash_mask;                 /* 0x7C */
    uInt hash_shift;                /* 0x80 */
    long block_start;               /* 0x84 */
    uInt match_length;              /* 0x88 */
    IPos prev_match;                /* 0x8C */
    int match_available;            /* 0x90 */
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
    ct_data dyn_ltree[HEAP_SIZE];   /* 0xBC */
    ct_data dyn_dtree[2*D_CODES+1]; /* 0x9B0 */
    char aUnkAA4[0x16E8 - 0xAA4];
    uch* l_buf;                     /* 0x16E8 */
    uInt lit_bufsize;               /* 0x16F0 */
    uInt last_lit;                  /* 0x16F4 */
    ush* d_buf;                     /* 0x16F8 */
    char aUnk1700[0x0C];
    uInt insert;                    /* 0x170C */
} deflate_state;

typedef enum
{
    need_more,      /* block not completed, need more input or more output */
    block_done,     /* block flush performed */
    finish_started, /* finish started, need only more output at next deflate */
    finish_done     /* finish done, accept no more input or output */
} block_state;

struct Object_1437F39C0;
struct Stream_140B5F460;
extern const uch g_00000001415C9060[MAX_MATCH - MIN_MATCH + 1];   // 0x00000001415C9060
extern const uch g_00000001415C9160[512];   // 0x00000001415C9160
void sub_0000000140B601E0(struct Object_1437F39C0*);   // 0x0000000140B601E0
void sub_0000000140B5F460(struct Stream_140B5F460* pStream);   // 0x0000000140B5F460
uInt longest_match(deflate_state* s, IPos cur_match);   // 0x0000000140B60010
void sub_0000000140B636F0(deflate_state* s, char* buf, uLong stored_len, int last);   // 0x0000000140B636F0
#define _length_code g_00000001415C9060
#define _dist_code g_00000001415C9160
#define fill_window(s) sub_0000000140B601E0((struct Object_1437F39C0*)(s))
#define flush_pending(strm) sub_0000000140B5F460((struct Stream_140B5F460*)(strm))
#define _tr_flush_block sub_0000000140B636F0

#define d_code(dist) \
   ((dist) < 256 ? _dist_code[dist] : _dist_code[256+((dist)>>7)])

# define _tr_tally_lit(s, c, flush) \
  { uch cc = (c); \
    s->d_buf[s->last_lit] = 0; \
    s->l_buf[s->last_lit++] = cc; \
    s->dyn_ltree[cc].Freq++; \
    flush = (s->last_lit == s->lit_bufsize-1); \
   }
# define _tr_tally_dist(s, distance, length, flush) \
  { uch len = (length); \
    ush dist = (distance); \
    s->d_buf[s->last_lit] = dist; \
    s->l_buf[s->last_lit++] = len; \
    dist--; \
    s->dyn_ltree[_length_code[len]+LITERALS+1].Freq++; \
    s->dyn_dtree[d_code(dist)].Freq++; \
    flush = (s->last_lit == s->lit_bufsize-1); \
  }

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) \
   (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), \
    match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], \
    s->head[s->ins_h] = (Pos)(str))

#define FLUSH_BLOCK_ONLY(s, last) { \
   _tr_flush_block(s, (s->block_start >= 0L ? \
                   (char*)&s->window[(unsigned)s->block_start] : \
                   (char*)Z_NULL), \
                (uLong)((long)s->strstart - s->block_start), \
                (last)); \
   s->block_start = s->strstart; \
   flush_pending(s->strm); \
}

#define FLUSH_BLOCK(s, last) { \
   FLUSH_BLOCK_ONLY(s, last); \
   if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; \
}

// 0x0000000140B60CD0
block_state sub_0000000140B60CD0(deflate_state* s, int flush)
{
    IPos hash_head;          /* head of hash chain */
    int bflush;              /* set if current block must be flushed */

    /* Process the input block. */
    for (;;) {
        /* Make sure that we always have enough lookahead, except
         * at the end of the input file. We need MAX_MATCH bytes
         * for the next match, plus MIN_MATCH bytes to insert the
         * string following the next match.
         */
        if (s->lookahead < MIN_LOOKAHEAD) {
            fill_window(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break; /* flush the current block */
        }

        /* Insert the string window[strstart .. strstart+2] in the
         * dictionary, and set hash_head to the head of the hash chain:
         */
        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        /* Find the longest match, discarding those <= prev_length.
         */
        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
            /* To simplify the code, we prevent matches with the string
             * of window index 0 (in particular we have to avoid a match
             * of the string with itself at the start of the input file).
             */
            s->match_length = longest_match (s, hash_head);
            /* longest_match() sets match_start */

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
                )) {

                /* If prev_match is also MIN_MATCH, match_start is garbage
                 * but we will ignore the current match anyway.
                 */
                s->match_length = MIN_MATCH-1;
            }
        }
        /* If there was a match at the previous step and the current
         * match is not better, output the previous match:
         */
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;
            /* Do not insert strings in hash table beyond this. */

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            /* Insert in hash table all strings up to the end of the match.
             * strstart-1 and strstart are already inserted. If there is not
             * enough lookahead, the last two strings are not inserted in
             * the hash table.
             */
            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
            /* If there was no match at the previous position, output a
             * single literal. If there was a match but the current match
             * is longer, truncate the previous match to a single literal.
             */
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
            /* There is no previous match to compare with, wait for
             * the next step to decide.
             */
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    if (s->match_available) {
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
