import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6
def gen():
    s=list(g6.gen())[1][1]
    s=s.replace('Ref_141054590* pRef, void* pArg5','Ref_141054590* pRef, Tag_141054590 tTag, void* pArg5').replace('struct Result_141054590;\n','struct Result_141054590;\nstruct Tag_141054590 {};\n')
    L='            tRef.sub_0000000140773F70(Chars_141054590(pName), pName->nLength & 0x3FFFFFFF);\n'
    assert L in s
    Ls=[L,'''        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            tRef.sub_0000000140773F70(pText, nLength);
        }
''','''        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            tRef.sub_0000000140773F70(Chars_141054590(pName), nLength);
        }
''','''            Set_141054590(tRef, View_141054590(pName));
''','''            Set_141054590(tRef, Chars_141054590(pName), pName->nLength & 0x3FFFFFFF);
''','''            tRef.sub_0000000140773F70(Data_141054590(pName), pName ? pName->nLength & 0x3FFFFFFF : 0);
''','''        {
            unsigned int nLength = pName ? pName->nLength & 0x3FFFFFFF : 0;
            tRef.sub_0000000140773F70(Data_141054590(pName), nLength);
        }
''']
    HP='''struct View_141054590
{
    const char* pText;
    unsigned int nLength;
    __forceinline View_141054590(const Name_141054590* p) : pText(Chars_141054590(p)), nLength(p->nLength & 0x3FFFFFFF) {}
};
__forceinline void Set_141054590(Ref_141054590& tRef, const View_141054590& tView) { tRef.sub_0000000140773F70(tView.pText, tView.nLength); }
__forceinline void Set_141054590(Ref_141054590& tRef, const char* pText, unsigned int nLength) { tRef.sub_0000000140773F70(pText, nLength); }

struct Source_141054590
'''
    C='    sub_00000001410546A0(pOut, pArg, &tRef, pArg5, pArg6);\n'; assert C in s
    N='''        const Name_141054590* pName = (const Name_141054590*)pSource->pOther;
'''
    for li,l in enumerate(Ls):
        for ci,c in enumerate(('    sub_00000001410546A0(pOut, pArg, &tRef, Tag_141054590(), pArg5, pArg6);\n','    Tag_141054590 tTag;\n    sub_00000001410546A0(pOut, pArg, &tRef, tTag, pArg5, pArg6);\n')):
            t=s.replace(L,l).replace(C,c).replace('struct Source_141054590\n',HP,1)
            yield '%d%d'%(li,ci),t
