import itertools,sys; sys.path.insert(0,'/root/s/tx'); from has import H
B2='    const bool bHas = pText && *pText;\n    if (bHas)\n        nHas = 1;'; B1='    if (pText && *pText)\n        nHas = 1;'
def g88():
    V='140F88940'
    HD='''// A shared text, after its count and length.
struct Shared_@
{
    unsigned char pad00[0x10];
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    unsigned char pad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
'''.replace('@',V)+H(V,'Shared_'+V,tx='p->aText')+'''// The characters of a text that is known to be there.
__forceinline char* Write_@(Shared_@* p)
{
    char* pText = p->aText;
    if (p->nLength < 0)
        pText = *(char**)pText;
    return pText;
}
struct Text_@
{
    Shared_@* p;                    // 0x00
};
void sub_00000001407E4FE0(Text_@* pText);   // 0x00000001407E4FE0
void sub_00000001407E4C80(Text_@* pText);   // 0x00000001407E4C80
void sub_00000001407F01C0(char* pText);   // 0x00000001407F01C0

// Changes the characters of a text in place, once the text is its own.
__forceinline void Fix_@(Text_@& t)
{
    if (HasText_@(t.p))
    {
        sub_00000001407E4FE0(&t);
        sub_00000001407F01C0(Write_@(t.p));
        sub_00000001407E4C80(&t);
    }
}
struct Named_@
{
    unsigned char pad00[0x14];
    unsigned short nFlags;                  // 0x14
    unsigned char pad16[0x68 - 0x16];
    Text_@ t68;                     // 0x68
    Text_@ t70;                     // 0x70
    unsigned char pad78[8];
    Text_@ t80;                     // 0x80
    unsigned char pad88[8];
    Text_@ t90;                     // 0x90
    unsigned char pad98[8];
    Text_@ tA0;                     // 0xA0
};

// Puts the paths of a thing in order, each in place.
// 0x0000000140F88940
bool sub_0000000140F88940(Named_@* pNamed)
{
    pNamed->nFlags &= ~8;
    Fix_@(pNamed->t68);
    Fix_@(pNamed->tA0);
    Fix_@(pNamed->t70);
    Fix_@(pNamed->t80);
    Fix_@(pNamed->t90);
    return true;
}
'''
    for b,f in itertools.product((0,1),range(4)):
        s=HD.replace('@',V)
        if b: s=s.replace(B1,B2)
        if f==1: s=s.replace('nFlags &= ~8;','nFlags = pNamed->nFlags & ~8;')
        if f==2: s=s.replace('nFlags &= ~8;','nFlags &= 0xFFF7;')
        if f==3: s=s.replace('    pNamed->nFlags &= ~8;','    bool bOk = true;\n    pNamed->nFlags &= ~8;').replace('return true;','return bOk;')
        yield '%d%d'%(b,f),s
