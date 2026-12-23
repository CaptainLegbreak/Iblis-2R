// is_counted_repeat from the published source of PCRE 8.41 (pcre_compile.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Written by Philip Hazel. Copyright (c) 1997-2016 University of Cambridge. All rights reserved.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// iblis: lang:c


typedef unsigned char pcre_uchar;
typedef int BOOL;
#define FALSE   0
#define TRUE    1
#define CHAR_COMMA                  '\054'
#define CHAR_0                      '\060'
#define CHAR_9                      '\071'
#define CHAR_RIGHT_CURLY_BRACKET    '\175'
#define IS_DIGIT(x) ((x) >= CHAR_0 && (x) <= CHAR_9)



// 0x00000001412CC490
BOOL is_counted_repeat(const pcre_uchar *p)
{
if (!IS_DIGIT(*p)) return FALSE;
p++;
while (IS_DIGIT(*p)) p++;
if (*p == CHAR_RIGHT_CURLY_BRACKET) return TRUE;

if (*p++ != CHAR_COMMA) return FALSE;
if (*p == CHAR_RIGHT_CURLY_BRACKET) return TRUE;

if (!IS_DIGIT(*p)) return FALSE;
p++;
while (IS_DIGIT(*p)) p++;

return (*p == CHAR_RIGHT_CURLY_BRACKET);
}
