typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

#define stbi__err(x, y) 0
#define STBI_ASSERT(x)

typedef unsigned short stbi__uint16;

#define STBI__ZFAST_BITS  9 // accelerate all cases in default tables
#define STBI__ZNUM_SYMBOLS 288

// zlib-style huffman encoding
typedef struct
{
    stbi__uint16 fast[1 << STBI__ZFAST_BITS];
    stbi__uint16 firstcode[16];
    int maxcode[17];
    stbi__uint16 firstsymbol[16];
    stbi_uc size[STBI__ZNUM_SYMBOLS];
    stbi__uint16 value[STBI__ZNUM_SYMBOLS];
} stbi__zhuffman;

typedef struct
{
    stbi_uc* zbuffer, * zbuffer_end;
    int num_bits;
    stbi__uint32 code_buffer;

    char* zout;
    char* zout_start;
    char* zout_end;
    int z_expandable;

    stbi__zhuffman z_length, z_distance;
} stbi__zbuf;

int stbi__zbuild_huffman(stbi__zhuffman* z, const stbi_uc* sizelist, int num);   // 0x0000000140BF4FB0
int stbi__parse_uncompressed_block(stbi__zbuf* a);   // 0x0000000140BF5B30
int stbi__compute_huffman_codes(stbi__zbuf* a);   // 0x0000000140BF56B0
int stbi__parse_huffman_block(stbi__zbuf* a);   // 0x0000000140BF5390

extern const stbi_uc stbi__zdefault_length[STBI__ZNUM_SYMBOLS];   // 0x00000001416B07A0
extern const stbi_uc stbi__zdefault_distance[32];   // 0x00000001416B0A88

inline stbi_uc stbi__zget8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end) return 0;
    return *z->zbuffer++;
}

inline void stbi__fill_bits(stbi__zbuf* z)
{
    do {
        STBI_ASSERT(z->code_buffer < (1U << z->num_bits));
        z->code_buffer |= (unsigned int)stbi__zget8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

inline unsigned int stbi__zreceive(stbi__zbuf* z, int n)
{
    unsigned int k;
    if (z->num_bits < n) stbi__fill_bits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

inline int stbi__parse_zlib_header(stbi__zbuf* a)
{
    int cmf = stbi__zget8(a);
    int cm = cmf & 15;
    /* int cinfo = cmf >> 4; */
    int flg = stbi__zget8(a);
    if ((cmf * 256 + flg) % 31 != 0) return stbi__err("bad zlib header", "Corrupt PNG"); // zlib spec
    if (flg & 32) return stbi__err("no preset dict", "Corrupt PNG"); // preset dictionary not allowed in png
    if (cm != 8) return stbi__err("bad compression", "Corrupt PNG"); // DEFLATE required for png
    // window = 1 << (8 + cinfo)... but who cares, we fully buffer output
    return 1;
}

// stb_image: stbi__parse_zlib, decodes a zlib stream block by block into the output buffer.
// 0x0000000140BF5C90
int stbi__parse_zlib(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!stbi__parse_zlib_header(a)) return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do {
        final = stbi__zreceive(a, 1);
        type = stbi__zreceive(a, 2);
        if (type == 0) {
            if (!stbi__parse_uncompressed_block(a)) return 0;
        }
        else if (type == 3) {
            return 0;
        }
        else {
            if (type == 1) {
                // use fixed code lengths
                if (!stbi__zbuild_huffman(&a->z_length, stbi__zdefault_length, STBI__ZNUM_SYMBOLS)) return 0;
                if (!stbi__zbuild_huffman(&a->z_distance, stbi__zdefault_distance, 32)) return 0;
            }
            else {
                if (!stbi__compute_huffman_codes(a)) return 0;
            }
            if (!stbi__parse_huffman_block(a)) return 0;
        }
    } while (!final);
    return 1;
}
