import itertools,sys,re; sys.path.insert(0,'/root/s/tx'); import m3
def gen():
    B={}
    for k,s in m3.gen(): B.setdefault(k,s)
    OLDV='struct StringView_1407E3410\n{\n    const char* pData;                      // 0x00\n    int nLength;                            // 0x08\n};\n'
    for k in ('11013','11053','11410','11000','11002','11012','11022','11032','10013','11412','11413'):
        s=B[k]
        i=s.index('// Characters and their number.\nstruct View_'); j=s.index('// A counted text.\n')
        V=s[i:j]; s=s[:i]+s[j:]
        s=s.replace('View_1407E3510','StringView_1407E3410')
        V=V.replace('View_1407E3510','StringView_1407E3410').replace('pText','pData')
        s=s.replace('t.pText','t.pData')
        for (a,ctor),(b,e),(c,nm),(d,sm),(f,lp) in itertools.product(enumerate(['','    __forceinline StringView_1407E3410() {}\n']),enumerate(['const','const&','app','noref']),enumerate([0,1,2,3]),enumerate([0,1]),enumerate([0,1,2])):
            v=V.replace('};\n','    __forceinline bool Empty() const { return !(pData && *pData && nLength); }\n'+ctor+'};\n')
            t=s.replace(OLDV,v)
            x=re.search(r'const StringView_1407E3410& v = [^;]*;\n *if \(v.pData && \*v.pData && v.nLength\)\n *tWhole\.[^;]*;',t)
            if x: 
                call='sub_00000001407E3410(t.nType)'
                r={'const':'const StringView_1407E3410 v = %s;'%call,'const&':'const StringView_1407E3410& v = %s;'%call,'noref':'StringView_1407E3410 v(%s);'%call,'app':'tWhole.AppendAny(%s);'%call}[e]
                body='\n                if (v.pData && *v.pData && v.nLength)\n                    ' if sm==0 else '\n                if (!v.Empty())\n                    '
                if e!='app': r+=body+('tWhole.Append(v);')
                else:
                    if sm: continue
                t=t.replace(x.group(0),r)
                t=t.replace('    Ref_1407E32A0(const Ref_1407E32A0& t);\n','    __forceinline void AppendAny(const StringView_1407E3410& t)\n    {\n        if (!t.Empty())\n            Append(t);\n    }\n    Ref_1407E32A0(const Ref_1407E32A0& t);\n',1)
            else: continue
            o='if (t.szShort && *t.szShort)\n                    tWhole.sub_00000001407E5090(t.szShort, StringLength_1407E3510(t.szShort));'
            if o not in t: o=re.search(r'const char\* szShort = t.szShort;.*?;\n(?= *\})',t,re.S).group(0).rstrip('\n')
            t=t.replace(o,[o,'if (t.szShort && *t.szShort)\n                    tWhole.Append(StringView_1407E3410(t.szShort));','const char* szShort = t.szShort;\n                if (szShort && *szShort)\n                    tWhole.Append(StringView_1407E3410(szShort));','const char* szShort = t.szShort;\n                if (szShort && *szShort)\n                    tWhole.sub_00000001407E5090(szShort, StringLength_1407E3510(szShort));'][nm])
            if lp==1: t=t.replace('const D2KindTxtStrc& t = g_000000014165AE20[p->nKind];','const D2KindTxtStrc* pKind = &g_000000014165AE20[p->nKind];').replace('t.nBase','pKind->nBase').replace('t.nFlags','pKind->nFlags').replace('t.szShort','pKind->szShort').replace('t.nType','pKind->nType')
            if lp==2: t=t.replace('for (const Param','const Param_1407E3510* p = pParams;\n    for (; p != pEnd; ++p)\n@@').replace('    const Param_1407E3510* pEnd = pParams + nParams;\n    const Param_1407E3510* p = pParams;','    const Param_1407E3510* p = pParams;\n    const Param_1407E3510* pEnd = p + nParams;'); t=re.sub(r'\n@@[^\n]*','',t)
            t=re.sub(r'    __forceinline void Append\(const StringView_1407E3410& t\) \{ if \(t\.[^\n]*\n[^\n]*\}\n','',t)
            yield k+'%d%d%d%d%d'%(a,b,c,d,f),t
