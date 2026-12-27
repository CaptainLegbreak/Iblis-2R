// iblis: lang:c
// unRLE_obuf_to_output_FAST of libbzip2 1.0.x: runs of the decoded block go out to the caller's buffer.
typedef unsigned char Bool;
typedef unsigned char UChar;
typedef int Int32;
typedef unsigned int UInt32;
#define True ((Bool)1)
#define False ((Bool)0)

typedef struct
{
    char* next_in;                          // 0x00
    unsigned int avail_in;                  // 0x08
    unsigned int total_in_lo32;             // 0x0C
    unsigned int total_in_hi32;             // 0x10
    char* next_out;                         // 0x18
    unsigned int avail_out;                 // 0x20
    unsigned int total_out_lo32;            // 0x24
    unsigned int total_out_hi32;            // 0x28
} bz_stream;

typedef struct
{
    bz_stream* strm;                        // 0x00
    Int32 state;                            // 0x08
    UChar state_out_ch;                     // 0x0C
    Int32 state_out_len;                    // 0x10
    Bool blockRandomised;                   // 0x14
    Int32 rNToGo;                           // 0x18
    Int32 rTPos;                            // 0x1C
    UInt32 bsBuff;                          // 0x20
    Int32 bsLive;                           // 0x24
    Int32 blockSize100k;                    // 0x28
    Bool smallDecompress;                   // 0x2C
    Int32 currBlockNo;                      // 0x30
    Int32 verbosity;                        // 0x34
    Int32 origPtr;                          // 0x38
    UInt32 tPos;                            // 0x3C
    Int32 k0;                               // 0x40
    Int32 unzftab[256];                     // 0x44
    Int32 nblock_used;                      // 0x444
    Int32 cftab[257];                       // 0x448
    Int32 cftabCopy[257];                   // 0x84C
    UInt32* tt;                             // 0xC50
    unsigned short* ll16;                   // 0xC58
    UChar* ll4;                             // 0xC60
    UInt32 storedBlockCRC;                  // 0xC68
    UInt32 storedCombinedCRC;               // 0xC6C
    UInt32 calculatedBlockCRC;              // 0xC70
    UInt32 calculatedCombinedCRC;           // 0xC74
    char _unk0xC78[0xEDD8];
    Int32 save_nblock;                      // 0xFA50
} DState;

static Int32 g_00000001415C9B10[512];    // 0x00000001415C9B10
#define BZ2_rNums g_00000001415C9B10
static UInt32 g_00000001415CA310[256];   // 0x00000001415CA310
#define BZ2_crc32Table g_00000001415CA310

#define BZ_UPDATE_CRC(crcVar, cha) { crcVar = (crcVar << 8) ^ BZ2_crc32Table[(crcVar >> 24) ^ ((UChar)cha)]; }
#define BZ_RAND_MASK ((s->rNToGo == 1) ? 1 : 0)
#define BZ_RAND_UPD_MASK if (s->rNToGo == 0) { s->rNToGo = BZ2_rNums[s->rTPos]; s->rTPos++; if (s->rTPos == 512) s->rTPos = 0; } s->rNToGo--;
#define BZ_GET_FAST(cccc) if (s->tPos >= (UInt32)100000 * (UInt32)s->blockSize100k) return True; s->tPos = s->tt[s->tPos]; cccc = (UChar)(s->tPos & 0xff); s->tPos >>= 8;
#define BZ_GET_FAST_C(cccc) if (c_tPos >= (UInt32)100000 * (UInt32)ro_blockSize100k) return True; c_tPos = c_tt[c_tPos]; cccc = (UChar)(c_tPos & 0xff); c_tPos >>= 8;

// 0x0000000140B646B0
Bool sub_0000000140B646B0(DState* s)
{
    UChar k1;

    if (s->blockRandomised)
    {
        while (True)
        {
            /* try to finish existing run */
            while (True)
            {
                if (s->strm->avail_out == 0) return False;
                if (s->state_out_len == 0) break;
                *((UChar*)(s->strm->next_out)) = s->state_out_ch;
                BZ_UPDATE_CRC(s->calculatedBlockCRC, s->state_out_ch);
                s->state_out_len--;
                s->strm->next_out++;
                s->strm->avail_out--;
                s->strm->total_out_lo32++;
                if (s->strm->total_out_lo32 == 0) s->strm->total_out_hi32++;
            }

            /* can a new run be started? */
            if (s->nblock_used == s->save_nblock + 1) return False;

            /* Only caused by corrupt data stream? */
            if (s->nblock_used > s->save_nblock + 1)
                return True;

            s->state_out_len = 1;
            s->state_out_ch = s->k0;
            BZ_GET_FAST(k1); BZ_RAND_UPD_MASK;
            k1 ^= BZ_RAND_MASK; s->nblock_used++;
            if (s->nblock_used == s->save_nblock + 1) continue;
            if (k1 != s->k0) { s->k0 = k1; continue; }

            s->state_out_len = 2;
            BZ_GET_FAST(k1); BZ_RAND_UPD_MASK;
            k1 ^= BZ_RAND_MASK; s->nblock_used++;
            if (s->nblock_used == s->save_nblock + 1) continue;
            if (k1 != s->k0) { s->k0 = k1; continue; }

            s->state_out_len = 3;
            BZ_GET_FAST(k1); BZ_RAND_UPD_MASK;
            k1 ^= BZ_RAND_MASK; s->nblock_used++;
            if (s->nblock_used == s->save_nblock + 1) continue;
            if (k1 != s->k0) { s->k0 = k1; continue; }

            BZ_GET_FAST(k1); BZ_RAND_UPD_MASK;
            k1 ^= BZ_RAND_MASK; s->nblock_used++;
            s->state_out_len = ((Int32)k1) + 4;
            BZ_GET_FAST(s->k0); BZ_RAND_UPD_MASK;
            s->k0 ^= BZ_RAND_MASK; s->nblock_used++;
        }
    }
    else
    {
        /* restore */
        UInt32 c_calculatedBlockCRC = s->calculatedBlockCRC;
        UChar c_state_out_ch = s->state_out_ch;
        Int32 c_state_out_len = s->state_out_len;
        Int32 c_nblock_used = s->nblock_used;
        Int32 c_k0 = s->k0;
        UInt32* c_tt = s->tt;
        UInt32 c_tPos = s->tPos;
        char* cs_next_out = s->strm->next_out;
        unsigned int cs_avail_out = s->strm->avail_out;
        Int32 ro_blockSize100k = s->blockSize100k;
        /* end restore */

        UInt32 avail_out_INIT = cs_avail_out;
        Int32 s_save_nblockPP = s->save_nblock + 1;
        unsigned int total_out_lo32_old;

        while (True)
        {
            /* try to finish existing run */
            if (c_state_out_len > 0)
            {
                while (True)
                {
                    if (cs_avail_out == 0) goto return_notr;
                    if (c_state_out_len == 1) break;
                    *((UChar*)(cs_next_out)) = c_state_out_ch;
                    BZ_UPDATE_CRC(c_calculatedBlockCRC, c_state_out_ch);
                    c_state_out_len--;
                    cs_next_out++;
                    cs_avail_out--;
                }
            s_state_out_len_eq_one:
                {
                    if (cs_avail_out == 0)
                    {
                        c_state_out_len = 1; goto return_notr;
                    };
                    *((UChar*)(cs_next_out)) = c_state_out_ch;
                    BZ_UPDATE_CRC(c_calculatedBlockCRC, c_state_out_ch);
                    cs_next_out++;
                    cs_avail_out--;
                }
            }
            /* Only caused by corrupt data stream? */
            if (c_nblock_used > s_save_nblockPP)
                return True;

            /* can a new run be started? */
            if (c_nblock_used == s_save_nblockPP)
            {
                c_state_out_len = 0; goto return_notr;
            };
            c_state_out_ch = c_k0;
            BZ_GET_FAST_C(k1); c_nblock_used++;
            if (k1 != c_k0)
            {
                c_k0 = k1; goto s_state_out_len_eq_one;
            };
            if (c_nblock_used == s_save_nblockPP)
                goto s_state_out_len_eq_one;

            c_state_out_len = 2;
            BZ_GET_FAST_C(k1); c_nblock_used++;
            if (c_nblock_used == s_save_nblockPP) continue;
            if (k1 != c_k0) { c_k0 = k1; continue; };

            c_state_out_len = 3;
            BZ_GET_FAST_C(k1); c_nblock_used++;
            if (c_nblock_used == s_save_nblockPP) continue;
            if (k1 != c_k0) { c_k0 = k1; continue; };

            BZ_GET_FAST_C(k1); c_nblock_used++;
            c_state_out_len = ((Int32)k1) + 4;
            BZ_GET_FAST_C(c_k0); c_nblock_used++;
        }

    return_notr:
        total_out_lo32_old = s->strm->total_out_lo32;
        s->strm->total_out_lo32 += (avail_out_INIT - cs_avail_out);
        if (s->strm->total_out_lo32 < total_out_lo32_old)
            s->strm->total_out_hi32++;

        /* save */
        s->calculatedBlockCRC = c_calculatedBlockCRC;
        s->state_out_ch = c_state_out_ch;
        s->state_out_len = c_state_out_len;
        s->nblock_used = c_nblock_used;
        s->k0 = c_k0;
        s->tt = c_tt;
        s->tPos = c_tPos;
        s->strm->next_out = cs_next_out;
        s->strm->avail_out = cs_avail_out;
        /* end save */
    }
    return False;
}
