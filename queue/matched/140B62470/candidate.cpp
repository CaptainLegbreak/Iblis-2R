// zlib init_block: clears the literal, distance and bit-length tree frequencies for a new block, counts the one
// end-of-block code, and resets the block's bit lengths and literal and match counts.

struct ct_data_140B62470
{
    unsigned short Freq;                // 0x00
    unsigned short Len;                 // 0x02
};

#define L_CODES 286
#define D_CODES 30
#define BL_CODES 19
#define HEAP_SIZE (2 * L_CODES + 1)
#define END_BLOCK 256

struct deflate_state_140B62470
{
    char aUnk0000[0xBC];
    ct_data_140B62470 dyn_ltree[HEAP_SIZE];         // 0x00BC
    ct_data_140B62470 dyn_dtree[2 * D_CODES + 1];   // 0x09B0
    ct_data_140B62470 bl_tree[2 * BL_CODES + 1];    // 0x0AA4
    char aUnk0B40[0x16F4 - 0xB40];
    unsigned int last_lit;              // 0x16F4
    unsigned short* d_buf;              // 0x16F8
    unsigned long opt_len;              // 0x1700
    unsigned long static_len;           // 0x1704
    unsigned int matches;               // 0x1708
};

// 0x0000000140B62470
void sub_0000000140B62470(deflate_state_140B62470* s)
{
    int n;

    for (n = 0; n < L_CODES; n++) s->dyn_ltree[n].Freq = 0;
    for (n = 0; n < D_CODES; n++) s->dyn_dtree[n].Freq = 0;
    for (n = 0; n < BL_CODES; n++) s->bl_tree[n].Freq = 0;

    s->dyn_ltree[END_BLOCK].Freq = 1;
    s->opt_len = s->static_len = 0L;
    s->last_lit = s->matches = 0;
}
