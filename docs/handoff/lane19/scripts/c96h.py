import sys,os,itertools,random,multiprocessing as mp,time
sys.path[:0]=['/home/claude/iblis-2r/contrib/permute']; os.chdir('/home/claude/iblis-2r')
import steps
VA='14047D030'; s=open('/home/claude/new/14047D030.cpp').read(); HEAD=s[:s.index('inline ')].split('struct ItemRef')[0]
S='const Selection_14047D860'; L='const List_14047D030'; I='Item_140CB4170*'
G=['inline @T GetList(int nMode)\n{\n    if (nMode == 1)\n        return 0;\n    return 1;\n}\n','inline @T GetList(int nMode)\n{\n    return nMode == 1 ? 0 : 1;\n}\n','inline @T GetList(int nMode)\n{\n    return nMode != 1;\n}\n','inline @T GetList(int nMode)\n{\n    @T nList = 0;\n    if (nMode != 1)\n        nList = 1;\n    return nList;\n}\n','inline @T GetList(int nMode)\n{\n    @T nList = 1;\n    if (nMode == 1)\n        nList = 0;\n    return nList;\n}\n','inline @T GetList(int nMode)\n{\n    switch (nMode)\n    {\n    case 1:\n        return 0;\n    default:\n        return 1;\n    }\n}\n']
T=['int','unsigned int','bool','unsigned char']
A='g_0000000141D26548'; B='g_0000000141D26570'; M='g_0000000141C814A4'
SE=[S+'& GetSelection()\n{\n    if (%s == 1)\n        return %s;\n    return %s;\n}\n'%(M,A,B), S+'& GetSelection()\n{\n    return %s == 1 ? %s : %s;\n}\n'%(M,A,B), S+'& GetSelection()\n{\n    if (%s != 1)\n        return %s;\n    return %s;\n}\n'%(M,B,A), S+'& GetSelection()\n{\n    %s* pSelection = &%s;\n    if (%s == 1)\n        pSelection = &%s;\n    return *pSelection;\n}\n'%(S,B,M,A),
 S+'& GetSelection(int nMode)\n{\n    if (nMode == 1)\n        return %s;\n    return %s;\n}\n'%(A,B), S+'& GetSelection(int nList)\n{\n    if (nList == 0)\n        return %s;\n    return %s;\n}\n'%(A,B)]
C='g_0000000141D26558'; D='g_0000000141D26598'
def V(ty,nm,m):
    c=C+'.'+m; d=D+'.'+m; h='inline %s %s(@T nList)\n{\n'%(ty,nm)
    return [h+b+'}\n' for b in ('    if (nList == 0)\n        return %s;\n    return %s;\n'%(c,d),'    return nList == 0 ? %s : %s;\n'%(c,d),'    return nList != 0 ? %s : %s;\n'%(d,c),'    if (nList)\n        return %s;\n    return %s;\n'%(d,c),
      '    %s nValue = %s;\n    if (nList == 0)\n        nValue = %s;\n    return nValue;\n'%(ty,d,c),'    %s nValue = %s;\n    if (nList)\n        nValue = %s;\n    return nValue;\n'%(ty,c,d),
      '    const List_14047D030& tList = nList == 0 ? %s : %s;\n    return tList.%s;\n'%(C,D,m),'    const List_14047D030* pList = nList == 0 ? &%s : &%s;\n    return pList->%s;\n'%(C,D,m),'    const List_14047D030* pList = &%s;\n    if (nList == 0)\n        pList = &%s;\n    return pList->%s;\n'%(D,C,m),
      '    const List_14047D030* pLists[2] = {&%s, &%s};\n    return pLists[nList]->%s;\n'%(C,D,m))]
XS=V('unsigned long long','GetCount','nSize'); XD=V('Item_140CB4170**','GetData','pData')
CH=[a+b.replace('nValue','pValue') for a in XS for b in XD]
F=['''inline %s Find(@T nList, @N nIndex)
{
    %s pResult = nullptr;
    if (@C)
    {
        if (%s pEntry = GetData(nList)[nIndex])
            pResult = pEntry;
    }
    return pResult;
}
'''%(I,I,I),'''inline %s Find(@T nList, @N nIndex)
{
    if (@C)
    {
        if (%s pEntry = GetData(nList)[nIndex])
            return pEntry;
    }
    return nullptr;
}
'''%(I,I),'''inline %s Find(@T nList, @N nIndex)
{
    if (@C)
        return GetData(nList)[nIndex];
    return nullptr;
}
'''%I,'''inline %s Find(@T nList, @N nIndex)
{
    return @C ? GetData(nList)[nIndex] : nullptr;
}
'''%I,'''inline %s Find(@T nList, @N nIndex)
{
    %s pResult = nullptr;
    if (@C)
    {
        %s* pData = GetData(nList);
        if (%s pEntry = pData[nIndex])
            pResult = pEntry;
    }
    return pResult;
}
'''%(I,I,I,I),'''inline %s Find(@T nList, @N nIndex)
{
    %s pResult = nullptr;
    if (@C)
    {
        %s* pData = GetData(nList) + nIndex;
        if (*pData)
            pResult = *pData;
    }
    return pResult;
}
'''%(I,I,I),'''inline %s* FindEntry(@T nList, @N nIndex)
{
    if (@C)
        return &GetData(nList)[nIndex];
    return nullptr;
}
inline %s Find(@T nList, @N nIndex)
{
    %s pResult = nullptr;
    if (%s* pEntry = FindEntry(nList, nIndex))
        pResult = *pEntry;
    return pResult;
}
'''%(I,I,I,I)]
CC=['nIndex < GetCount(nList)','GetCount(nList) > nIndex']
NT=['unsigned long long','const unsigned long long&','long long']
MA=['''    %s& tSelection = GetSelection(@A);
    %s pResult = nullptr;
    if (tSelection.bValid)
        pResult = Find(GetList(@M), tSelection.nIndex);
    return pResult;
'''%(S,I),'''    %s& tSelection = GetSelection(@A);
    if (!tSelection.bValid)
        return nullptr;
    return Find(GetList(@M), tSelection.nIndex);
'''%S,'''    %s& tSelection = GetSelection(@A);
    if (tSelection.bValid)
        return Find(GetList(@M), tSelection.nIndex);
    return nullptr;
'''%S,'''    %s& tSelection = GetSelection(@A);
    if (tSelection.bValid)
    {
        if (%s pItem = Find(GetList(@M), tSelection.nIndex))
            return pItem;
    }
    return nullptr;
'''%(S,I),'''    %s tSelection = GetSelection(@A);
    %s pResult = nullptr;
    if (tSelection.bValid)
        pResult = Find(GetList(@M), tSelection.nIndex);
    return pResult;
'''%(S,I),'''    %s pResult = nullptr;
    %s* pSelection = &GetSelection(@A);
    if (pSelection->bValid)
    {
        const unsigned long long nIndex = pSelection->nIndex;
        pResult = Find(GetList(@M), nIndex);
    }
    return pResult;
'''%(I,S),'''    %s pResult = nullptr;
    %s* pSelection = &GetSelection(@A);
    if (pSelection->bValid)
    {
        const @T nList = GetList(@M);
        pResult = Find(nList, pSelection->nIndex);
    }
    return pResult;
'''%(I,S)]
MO=[M,'nMode','L']
def mk(c):
    g,t,se,ch,f,cc,nt,ma,mo=c
    a={4:M if mo==0 else 'nMode',5:'GetList(%s)'%(M if mo==0 else 'nMode')}.get(se,'')
    b=MA[ma].replace('@A',a).replace('@M',M if mo==0 else 'nMode')
    if mo: b='    const int nMode = %s;\n'%M+b
    x=G[g]+'inline '+SE[se]+'inline '+CH[ch]+F[f].replace('@C',CC[cc]).replace('@D',['nIndex < tList.nSize','tList.nSize > nIndex'][cc]).replace('@N',NT[nt])+'\n// The selected character of the current mode\'s list, or null when none is selected.\n// 0x000000014047D030\n'+'Item_140CB4170* sub_000000014047D030(struct Owner_140CB4170*)\n{\n'+b+'}\n'
    return HEAD+x.replace('@T',T[t])
def ev(b): return steps.ev(VA,b)
RF='struct ItemRef_14047D860\n{\n    int nMode;                      // 0x00\n    unsigned long long nIndex;      // 0x08\n};\n'
F2=["""inline Item_140CB4170* Find(@P tRef)
{
    Item_140CB4170* pResult = nullptr;
    if (@V)
    {
        if (Item_140CB4170* pEntry = GetEntry(@Q))
            pResult = pEntry;
    }
    return pResult;
}
""","""inline Item_140CB4170* Find(@P tRef)
{
    if (@V)
        return GetEntry(@Q);
    return nullptr;
}
""","""inline Item_140CB4170* Find(@P tRef)
{
    if (@V)
    {
        if (Item_140CB4170* pEntry = GetEntry(@Q))
            return pEntry;
    }
    return nullptr;
}
""","""inline Item_140CB4170* Find(@P tRef)
{
    return @V ? GetEntry(@Q) : nullptr;
}
"""]
F2+=[]
for raw in ('    return @V ? GetEntry(@Q) : nullptr;\n','    if (@V)\n        return GetEntry(@Q);\n    return nullptr;\n','    Item_140CB4170* pEntry = nullptr;\n    if (@V)\n        pEntry = GetEntry(@Q);\n    return pEntry;\n'):
    h='inline Item_140CB4170* FindRaw(@P tRef)\n{\n'+raw+'}\ninline Item_140CB4170* Find(@P tRef)\n{\n'
    F2+=[h+'    Item_140CB4170* pResult = nullptr;\n    if (Item_140CB4170* pEntry = FindRaw(tRef))\n        pResult = pEntry;\n    return pResult;\n}\n', h+'    if (Item_140CB4170* pEntry = FindRaw(tRef))\n        return pEntry;\n    return nullptr;\n}\n',h+'    Item_140CB4170* pEntry = FindRaw(tRef);\n    return pEntry ? pEntry : nullptr;\n}\n']
PT=['ItemRef_14047D860','const ItemRef_14047D860&']
EN=["""inline Item_140CB4170* GetEntry(@P tRef)
{
    return GetData(tRef.nMode)[tRef.nIndex];
}
""","""inline Item_140CB4170* GetEntry(@P tRef)
{
    Item_140CB4170** pEntries = GetData(tRef.nMode);
    return pEntries[tRef.nIndex];
}
""","""inline Item_140CB4170* GetEntry(int nMode, unsigned long long nIndex)
{
    return GetData(nMode)[nIndex];
}
"""]
IV=['GetCount(tRef.nMode) > tRef.nIndex','tRef.nIndex < GetCount(tRef.nMode)','IsValid(tRef)']+['IsValid(tRef)']*7
IVD="""inline bool IsValid(@P tRef)
{
    return GetCount(tRef.nMode) > tRef.nIndex;
}
"""
IVX=["    const unsigned long long nIndex = tRef.nIndex;\n    return GetCount(tRef.nMode) > nIndex;\n","    const unsigned long long nIndex = tRef.nIndex;\n    const unsigned long long nCount = GetCount(tRef.nMode);\n    return nCount > nIndex;\n","    return !(tRef.nIndex >= GetCount(tRef.nMode));\n","    return !(GetCount(tRef.nMode) <= tRef.nIndex);\n","    const unsigned long long& nIndex = tRef.nIndex;\n    return GetCount(tRef.nMode) > nIndex;\n","    if (tRef.nIndex >= GetCount(tRef.nMode))\n        return false;\n    return true;\n","    const unsigned long long nCount = GetCount(tRef.nMode);\n    return nCount > tRef.nIndex;\n"]
MK=['{%s, %s}','a;'] 
M2=["""    const Selection_14047D860& tSelection = GetSelection(@A);
    Item_140CB4170* pResult = nullptr;
    if (tSelection.bValid)
    {
        @R
        pResult = Find(tRef);
    }
    return pResult;
""","""    const Selection_14047D860& tSelection = GetSelection(@A);
    if (!tSelection.bValid)
        return nullptr;
    @R
    return Find(tRef);
""","""    const Selection_14047D860& tSelection = GetSelection(@A);
    if (tSelection.bValid)
    {
        @R
        return Find(tRef);
    }
    return nullptr;
""","""    const Selection_14047D860& tSelection = GetSelection(@A);
    if (tSelection.bValid)
    {
        @R
        if (Item_140CB4170* pItem = Find(tRef))
            return pItem;
    }
    return nullptr;
"""]
M2+=["""    const Selection_14047D860& tSelection = GetSelection(@A);
    Item_140CB4170* pResult = nullptr;
    if (tSelection.bValid)
    {
        @R
        if (Item_140CB4170* pItem = Find(tRef))
            pResult = pItem;
    }
    return pResult;
""","""    const Selection_14047D860& tSelection = GetSelection(@A);
    Item_140CB4170* pResult = nullptr;
    if (tSelection.bValid)
    {
        @R
        Item_140CB4170* pItem = Find(tRef);
        pResult = pItem ? pItem : nullptr;
    }
    return pResult;
""","""    Item_140CB4170* pResult = nullptr;
    if (GetSelection(@A).bValid)
    {
        const Selection_14047D860& tSelection = GetSelection(@A);
        @R
        Item_140CB4170* const pItem = Find(tRef);
        if (pItem != nullptr)
            pResult = pItem;
    }
    return pResult;
"""]
R2=['ItemRef_14047D860 tRef = {@L, tSelection.nIndex};','ItemRef_14047D860 tRef;\n        tRef.nMode = @L;\n        tRef.nIndex = tSelection.nIndex;','ItemRef_14047D860 tRef;\n        tRef.nIndex = tSelection.nIndex;\n        tRef.nMode = @L;','ItemRef_14047D860 tRef = MakeRef(@L, tSelection.nIndex);','ItemRef_14047D860 tRef = MakeRef(@L, tSelection);']
RD=['','','','inline ItemRef_14047D860 MakeRef(int nMode, unsigned long long nIndex)\n{\n    ItemRef_14047D860 tRef = {nMode, nIndex};\n    return tRef;\n}\n','inline ItemRef_14047D860 MakeRef(int nMode, const Selection_14047D860& tSelection)\n{\n    ItemRef_14047D860 tRef = {nMode, tSelection.nIndex};\n    return tRef;\n}\n']
def mk(c):
    g,t,se,ch,f,pt,en,iv,ma,r,mo=c
    a={4:M if mo==0 else 'nMode',5:'GetList(%s)'%(M if mo==0 else 'nMode')}.get(se,'')
    l='GetList(%s)'%(M if mo==0 else 'nMode')
    b=M2[ma].replace('@A',a).replace('@R',R2[r].replace('@L',l))
    if ma==1: b=b.replace('\n        tRef','\n    tRef')
    if mo: b='    const int nMode = %s;\n'%M+b
    x=G[g]+'inline '+SE[se]+CH[ch]+(IVD if iv==2 else IVD.replace('    return GetCount(tRef.nMode) > tRef.nIndex;\n',IVX[iv-3]) if iv>2 else '')+EN[en]+F2[f].replace('@V',IV[iv]).replace('@Q','tRef.nMode, tRef.nIndex' if en==2 else 'tRef')+RD[r]
    return HEAD+RF+(x.replace('@P',PT[pt])+'\n// The selected character of the current mode\'s list, or null when none is selected.\n// 0x000000014047D030\nItem_140CB4170* sub_000000014047D030(struct Owner_140CB4170*)\n{\n'+b+'}\n').replace('@T',T[t])
DIM=[6,3,6,100,len(F2),2,3,3,len(M2),5,2]
if __name__=='__main__':
    import ast
    t0=time.time(); seen={}; rnd=random.Random(int(sys.argv[2])); T_=int(sys.argv[1])
    st=[tuple(rnd.randrange(d) for d in DIM[:-1])+(0,) for _ in range(400)]
    with mp.Pool(3) as P:
        def run(cs):
            cs=[c for c in cs if c not in seen]
            for r in P.imap_unordered(ev,[[(str(c),mk(c)) for c in cs[i:i+25]] for i in range(0,len(cs),25)]):
                for x in r or []: seen[ast.literal_eval(x[1])]=(x[0],x[2])
        run(st); done=set()
        while time.time()-t0<T_:
            c=min((v[0],rnd.random(),k) for k,v in seen.items() if k not in done)[2]; done.add(c)
            nb=[c[:i]+(v,)+c[i+1:] for i in range(len(DIM)) if i!=3 for v in range(DIM[i])]+[c[:3]+((c[3]//10)*10+v,)+c[4:] for v in range(10)]+[c[:3]+(v*10+c[3]%10,)+c[4:] for v in range(10)]
            run(nb); b=min((v[0],k) for k,v in seen.items())
            if b[0]==0: print('MATCH'); break
    R=sorted((v[0],k) for k,v in seen.items()); print(len(R),len(done)); 
    for r in R[:8]: print(r)
    open('/tmp/c96.cpp','w').write(seen[R[0][1]][1])
