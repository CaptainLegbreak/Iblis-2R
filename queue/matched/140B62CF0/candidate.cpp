// 0x0000000140B62CF0  zlib scan_tree (trees.c): scans a literal or distance tree to work out the
// frequencies of the codes in the bit-length tree.

struct ct_data_140B62CF0
{
    unsigned short Freq;                // 0x00
    unsigned short Len;                 // 0x02
};

struct deflate_state_140B62CF0
{
    char aUnk0000[0xAA4];
    ct_data_140B62CF0 bl_tree[2 * 19 + 1]; // 0xAA4
};

#define REP_3_6      16
#define REPZ_3_10    17
#define REPZ_11_138  18

// 0x0000000140B62CF0
void sub_0000000140B62CF0(deflate_state_140B62CF0* s, ct_data_140B62CF0* tree, int max_code)
{
    int n;
    int prevlen = -1;
    int curlen;
    int nextlen = tree[0].Len;
    int count = 0;
    int max_count = 7;
    int min_count = 4;

    if (nextlen == 0) max_count = 138, min_count = 3;
    tree[max_code + 1].Len = (unsigned short)0xffff;

    for (n = 0; n <= max_code; n++) {
        curlen = nextlen; nextlen = tree[n + 1].Len;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            s->bl_tree[curlen].Freq += count;
        } else if (curlen != 0) {
            if (curlen != prevlen) s->bl_tree[curlen].Freq++;
            s->bl_tree[REP_3_6].Freq++;
        } else if (count <= 10) {
            s->bl_tree[REPZ_3_10].Freq++;
        } else {
            s->bl_tree[REPZ_11_138].Freq++;
        }
        count = 0; prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138, min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6, min_count = 3;
        } else {
            max_count = 7, min_count = 4;
        }
    }
}
