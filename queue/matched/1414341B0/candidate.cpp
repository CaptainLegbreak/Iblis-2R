// ICU's u_charType: the general category of a code point, read from the character properties trie
// (UTRIE2_GET16 on propsTrie, the index and the 16-bit data sharing one array), low five bits.
typedef unsigned short uint16_t;
typedef int UChar32;
typedef signed char int8_t;
typedef unsigned int uint32_t;
typedef int int32_t;

extern const unsigned short g_00000001416FA0B0[];   // 0x00000001416FA0B0

#define UTRIE2_SHIFT_1 11
#define UTRIE2_SHIFT_2 5
#define UTRIE2_INDEX_SHIFT 2
#define UTRIE2_DATA_MASK 0x1f
#define UTRIE2_INDEX_2_MASK 0x3f
#define UTRIE2_LSCP_INDEX_2_OFFSET 0x800
#define UTRIE2_INDEX_1_OFFSET 0x840
#define UTRIE2_OMITTED_BMP_INDEX_1_LENGTH 0x20
#define UTRIE2_BAD_UTF8_DATA_OFFSET 0x80

#define _UTRIE2_INDEX_RAW(offset, trieIndex, c) \
    (((int32_t)((trieIndex)[(offset)+((c)>>UTRIE2_SHIFT_2)]) <<UTRIE2_INDEX_SHIFT)+((c)&UTRIE2_DATA_MASK))
#define _UTRIE2_INDEX_FROM_SUPP(trieIndex, c) \
    (((int32_t)((trieIndex)[ \
        (trieIndex)[(UTRIE2_INDEX_1_OFFSET-UTRIE2_OMITTED_BMP_INDEX_1_LENGTH)+ \
                      ((c)>>UTRIE2_SHIFT_1)]+ \
        (((c)>>UTRIE2_SHIFT_2)&UTRIE2_INDEX_2_MASK)]) \
    <<UTRIE2_INDEX_SHIFT)+ \
    ((c)&UTRIE2_DATA_MASK))
#define _UTRIE2_INDEX_FROM_CP(trieIndex, asciiOffset, highStart, highValueIndex, c) \
    ((uint32_t)(c)<0xd800 ? \
        _UTRIE2_INDEX_RAW(0, trieIndex, c) : \
        (uint32_t)(c)<=0xffff ? \
            _UTRIE2_INDEX_RAW( \
                (c)<=0xdbff ? UTRIE2_LSCP_INDEX_2_OFFSET-(0xd800>>UTRIE2_SHIFT_2) : 0, \
                trieIndex, c) : \
            (uint32_t)(c)>0x10ffff ? \
                (asciiOffset)+UTRIE2_BAD_UTF8_DATA_OFFSET : \
                (c)>=(highStart) ? \
                    (highValueIndex) : \
                    _UTRIE2_INDEX_FROM_SUPP(trieIndex, c))

// 0x00000001414341B0
int8_t sub_00000001414341B0(UChar32 c)
{
    uint32_t props = ((const uint16_t*)g_00000001416FA0B0)[_UTRIE2_INDEX_FROM_CP((const uint16_t*)g_00000001416FA0B0, 0x1138, 0x110000, 0x5128, c)];
    return (int8_t)(props & 0x1f);
}
