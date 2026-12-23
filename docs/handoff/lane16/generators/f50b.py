import itertools,sys; sys.path.insert(0,'/root/s/tx'); import f50
S=dict(f50.gen())
SUB='''                const unsigned int nLength = tAll.nLength > 4 ? tAll.nLength - 4 : 0;
                const char* pText = tAll.nLength > 4 ? tAll.pText + 4 : nullptr;
'''
X={'0':SUB,'1':'''                unsigned int nLength = 0;
                if (tAll.nLength > 4)
                    nLength = tAll.nLength - 4;
                const char* pText = nullptr;
                if (tAll.nLength > 4)
                    pText = tAll.pText + 4;
''','2':'''                const TextView_140F50EF0 tRest = tAll.From(4);
                const unsigned int nLength = tRest.nLength;
                const char* pText = tRest.pText;
''','3':'''                const TextView_140F50EF0 tRest = tAll.From2(4);
                const unsigned int nLength = tRest.nLength;
                const char* pText = tRest.pText;
'''}
CT='    __forceinline TextView_140F50EF0(const char* p, unsigned int n) : pText(p), nLength(n) {}\n'
FR=CT+'''    __forceinline TextView_140F50EF0 From(unsigned int n) const { return TextView_140F50EF0(nLength > n ? pText + n : nullptr, nLength > n ? nLength - n : 0); }
    __forceinline TextView_140F50EF0 From2(unsigned int n) const
    {
        unsigned int nNew = 0;
        if (nLength > n)
            nNew = nLength - n;
        const char* pNew = nullptr;
        if (nLength > n)
            pNew = pText + n;
        return TextView_140F50EF0(pNew, nNew);
    }
    __forceinline bool operator==(const TextView_140F50EF0& t) const { return nLength == t.nLength && (!nLength || !memcmp(pText, t.pText, nLength)); }
'''
IN='            const Input_140F50EF0& tInput = pInputs->pInputs[i];\n'
EQ='if (tCurve.nLength == nLength && (!tCurve.nLength || !memcmp(tCurve.pText, pText, tCurve.nLength)))'
def gen():
    for b,x,i,e,l,g in itertools.product(('sal','qal'),X,(0,1),(0,1),(0,1,2),(0,1,2)):
        s=S[b]; assert SUB in s and CT in s and IN in s and EQ in s
        s=s.replace(SUB,X[x]).replace(CT,FR)
        if i: s=s.replace(IN,'').replace('tInput.','pInputs->pInputs[i].')
        if e:
            if x in '01': continue
            s=s.replace(EQ,'if (tCurve == tRest)')
        if l==1: s=s.replace('const unsigned int* pIndices','const unsigned int* const pIndices').replace('const TextView_140F50EF0 tCurve = ppCurves[j]->tName.View();','const Curve_140F50EF0* pCurve = ppCurves[j];\n                    const TextView_140F50EF0 tCurve = pCurve->tName.View();')
        if l==2: s=s.replace('pSet->nCurves;\n','pSet->nCurves;\n',1).replace('unsigned int j = 0; j < nCurves','unsigned int j = 0; j != nCurves')
        if g==1: s=s.replace('        const SharedText_140EA60C0* p = Text();\n','').replace('Length_140F50EF0(p);\n        const','Length_140F50EF0(Text());\n        const').replace('Data_140F50EF0(p);\n        return','Data_140F50EF0(Text());\n        return')
        if g==2: s=s.replace('''        const unsigned int n = Length_140F50EF0(p);
        const char* s = Data_140F50EF0(p);
        return TextView_140F50EF0(s, n);''','        return TextView_140F50EF0(Data_140F50EF0(p), Length_140F50EF0(p));')
        yield b+x+'%d%d%d%d'%(i,e,l,g),s
