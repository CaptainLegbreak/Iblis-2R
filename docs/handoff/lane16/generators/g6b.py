import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6
def gen():
    s=list(g6.gen())[1][1]
    s=s.replace('Ref_1410D8860* pRef, void* pArg5','Ref_1410D8860* pRef, Tag_1410D8860 tTag, void* pArg5').replace('struct Result_1410D8860;\n','struct Result_1410D8860;\nstruct Tag_1410D8860 {};\n')
    L='            tRef.sub_00000001407E5090(Chars_1410D8860(pName), pName->nLength & 0x3FFFFFFF);\n'
    assert L in s
    Ls=[L,'''        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            tRef.sub_00000001407E5090(pText, nLength);
        }
''','''        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            tRef.sub_00000001407E5090(Chars_1410D8860(pName), nLength);
        }
''','''            Set_1410D8860(tRef, View_1410D8860(pName));
''','''            Set_1410D8860(tRef, Chars_1410D8860(pName), pName->nLength & 0x3FFFFFFF);
''','''            tRef.sub_00000001407E5090(Data_1410D8860(pName), pName ? pName->nLength & 0x3FFFFFFF : 0);
''','''        {
            unsigned int nLength = pName ? pName->nLength & 0x3FFFFFFF : 0;
            tRef.sub_00000001407E5090(Data_1410D8860(pName), nLength);
        }
''']
    HP='''struct View_1410D8860
{
    const char* pText;
    unsigned int nLength;
    __forceinline View_1410D8860(const Name_1410D8860* p) : pText(Chars_1410D8860(p)), nLength(p->nLength & 0x3FFFFFFF) {}
};
__forceinline void Set_1410D8860(Ref_1410D8860& tRef, const View_1410D8860& tView) { tRef.sub_00000001407E5090(tView.pText, tView.nLength); }
__forceinline void Set_1410D8860(Ref_1410D8860& tRef, const char* pText, unsigned int nLength) { tRef.sub_00000001407E5090(pText, nLength); }

struct Source_1410D8860
'''
    C='    sub_00000001410D8970(pOut, pArg, &tRef, pArg5, pArg6);\n'; assert C in s
    N='''        const Name_1410D8860* pName = (const Name_1410D8860*)pSource->pOther;
'''
    for li,l in enumerate(Ls):
        for ci,c in enumerate(('    sub_00000001410D8970(pOut, pArg, &tRef, Tag_1410D8860(), pArg5, pArg6);\n','    Tag_1410D8860 tTag;\n    sub_00000001410D8970(pOut, pArg, &tRef, tTag, pArg5, pArg6);\n')):
            t=s.replace(L,l).replace(C,c).replace('struct Source_1410D8860\n',HP,1)
            yield '%d%d'%(li,ci),t
