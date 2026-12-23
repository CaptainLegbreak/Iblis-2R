import itertools,sys,re; sys.path.insert(0,'/root/s/tx'); import m2
def gen():
    d=dict((k.split('|')[0]+k.split('|')[3][:12],s) for k,s in m2.gen())
    # base by code
    L=[('i32u',d['000T.nBase != 0'] if '000T.nBase != 0' in d else None)]
    base={}
    for k,s in m2.gen(): base.setdefault(k.split('|')[0],s)
    P='    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090\n'
    A1='    __forceinline void Append(const char* szPath) { sub_00000001407E5090(szPath, StringLength_1407E3510(szPath)); }\n'
    V='''struct View_1407E3510
{
    const char* pText;                      // 0x00
    int nLength;                            // 0x08

    @CT@
};
'''
    CT=['__forceinline View_1407E3510(const char* sz) : pText(sz), nLength(StringLength_1407E3510(sz)) {}','__forceinline View_1407E3510(const char* sz) : pText(sz) { nLength = StringLength_1407E3510(pText); }','__forceinline View_1407E3510(const char* sz) : pText(sz), nLength(0) { if (sz) nLength = StringLength_1407E3510(sz); }','__forceinline View_1407E3510(const char* sz) { nLength = StringLength_1407E3510(sz); pText = sz; }',
     'template<int N> __forceinline View_1407E3510(const char (&sz)[N]) : pText(sz), nLength(StringLength_1407E3510(sz)) {}','template<int N> __forceinline View_1407E3510(const char (&sz)[N]) { pText = sz; nLength = StringLength_1407E3510(pText); }']
    AP=['__forceinline void Append(const View_1407E3510& t) { sub_00000001407E5090(t.pText, t.nLength); }','__forceinline void Append(View_1407E3510 t) { sub_00000001407E5090(t.pText, t.nLength); }','__forceinline void Append(const View_1407E3510& t) { const char* p = t.pText; unsigned int n = t.nLength; sub_00000001407E5090(p, n); }','__forceinline void Append(const View_1407E3510& t) { unsigned int n = t.nLength; sub_00000001407E5090(t.pText, n); }']
    for k in ('000','100','110','200','300','104','114','102','101','013','003'):
        s=base[k]; yield k+'plain',s
        for (i,c),(j,a) in itertools.product(enumerate(CT),enumerate(AP)):
            t=s.replace(A1,'    '+a+'\n'); assert t!=s
            t=t.replace('// A counted text.\n','// Characters and their number.\n'+V.replace('@CT@',c)+'// A counted text.\n')
            t=re.sub(r'tWhole\.Append\(("[^"]*")\)',r'tWhole.Append(View_1407E3510(\1))',t)
            t=t.replace('tWhole.Append(t.szShort)','tWhole.sub_00000001407E5090(t.szShort, StringLength_1407E3510(t.szShort))')
            yield k+'%d%d'%(i,j),t
