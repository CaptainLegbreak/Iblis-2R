// 0x0000000140B62640  zlib pqdownheap: restores the heap property by moving node k down the Huffman heap,
// exchanging it with the smaller of its two children (by frequency, then depth) until it is no larger than both.

struct ct_data_140B62640
{
    unsigned short Freq;                // 0x00
    unsigned short Len;                 // 0x02
};

struct deflate_state_140B62640
{
    char aUnk0000[0xBA8];
    int heap[2 * 286 + 1];              // 0xBA8
    int heap_len;                       // 0x149C
    int heap_max;                       // 0x14A0
    unsigned char depth[2 * 286 + 1];   // 0x14A4
};

#define smaller(tree, n, m, depth) \
    (tree[n].Freq < tree[m].Freq || (tree[n].Freq == tree[m].Freq && depth[n] <= depth[m]))

// 0x0000000140B62640
void sub_0000000140B62640(deflate_state_140B62640* s, ct_data_140B62640* tree, int k)
{
    int v = s->heap[k];
    int j = k << 1;
    while (j <= s->heap_len)
    {
        if (j < s->heap_len && smaller(tree, s->heap[j + 1], s->heap[j], s->depth))
            j++;
        if (smaller(tree, v, s->heap[j], s->depth))
            break;
        s->heap[k] = s->heap[j];
        k = j;
        j <<= 1;
    }
    s->heap[k] = v;
}
