// PCRE (8.x, 8-bit) add_list_to_class: adds each run of consecutive characters in a NOTACHAR-ended list to a class,
// leaving out the one that starts with `except`; returns how many 8-bit characters were added.
typedef unsigned char pcre_uint8;
typedef unsigned char pcre_uchar;
typedef unsigned int pcre_uint32;
struct compile_data;

#define NOTACHAR 0xffffffff

// add_to_class
int sub_00000001412CF6A0(pcre_uint8* classbits, pcre_uchar** uchardptr, int options, compile_data* cd, pcre_uint32 start, pcre_uint32 end);   // 0x00000001412CF6A0

// 0x00000001412CFAF0
int sub_00000001412CFAF0(pcre_uint8* classbits, pcre_uchar** uchardptr, int options, compile_data* cd,
                         const pcre_uint32* p, unsigned int except)
{
    int n8 = 0;
    while (p[0] < NOTACHAR)
    {
        int n = 0;
        if (p[0] != except)
        {
            while (p[n + 1] == p[0] + n + 1)
                n++;
            n8 += sub_00000001412CF6A0(classbits, uchardptr, options, cd, p[0], p[n]);
        }
        p += n + 1;
    }
    return n8;
}
