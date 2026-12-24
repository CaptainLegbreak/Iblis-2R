import sys; sys.argv=['x','1','1']; sys.path.insert(0,'.')
import c96h as m, multiprocessing as mp, random, time
SIG='Item_140D37580* sub_00000001404C9460(struct Owner_140D37580*)\n{\n'
MK='\n// The selected character'
W=[None,'    return GetSelected();\n','    Item_140D37580* pItem = GetSelected();\n    return pItem;\n','    if (Item_140D37580* pItem = GetSelected())\n        return pItem;\n    return nullptr;\n',
 'R    Item_140D37580* pItem = nullptr;\n    GetSelected(pItem);\n    return pItem;\n','R    Item_140D37580* pItem;\n    GetSelected(pItem);\n    return pItem;\n','    Item_140D37580* pItem = nullptr;\n    if (Item_140D37580* pFound = GetSelected())\n        pItem = pFound;\n    return pItem;\n',
 'S','    Item_140D37580* const& pItem = GetSelected();\n    return pItem;\n','T']
def mk(c):
    s=m.mk(c[:11]); w=W[c[11]]
    if w is None: return s
    i=s.index(MK); j=s.index(SIG)
    head,cm,body=s[:i],s[i:j],s[j+len(SIG):]
    if w=='S': return s[:j]+SIG+body.replace('    return pResult;\n','    Item_140D37580* const pSelected = pResult;\n    return pSelected;\n')
    if w=='T': return s[:j]+SIG+'    auto Get = [&]() -> Item_140D37580*\n    {\n'+body.rstrip()[:-1]+'    };\n    return Get();\n}\n'
    if w[0]=='R':
        b=body.replace('    Item_140D37580* pResult = nullptr;\n','    pResult = nullptr;\n').replace('    return pResult;\n','')
        if 'return' in b: b='    pResult = [&]() -> Item_140D37580* {\n'+body.rstrip()[:-1]+'    }();\n}\n'
        return head+'inline void GetSelected(Item_140D37580*& pResult)\n{\n'+b+cm+SIG+w[1:]+'}\n'
    return head+'inline Item_140D37580* GetSelected()\n{\n'+body+cm+SIG+w+'}\n'
def main(al,T,out='/home/claude/new/1404C9460.cpp'):
    random.shuffle(al); R=[]; t=time.time()
    with mp.Pool(3) as P:
        for r in P.imap_unordered(m.ev,[[(str(c),mk(c)) for c in al[i:i+20]] for i in range(0,len(al),20)]):
            R+=r or []
            if time.time()-t>T or (r and min(x[0] for x in r)==0): break
    R.sort(key=lambda x:x[0]); print(len(al),len(R))
    for x in R[:12]: print(x[0],x[1],x[3][:90])
    if R and out: open(out,'w').write(R[0][2])
    return R
if __name__=='__main__':
    main([(0,0,0,ch,f,pt,en,iv,ma,r,0,w) for ch in (10,14) for f in (0,1,3,4,6) for pt in (0,1) for en in (0,2) for iv in (0,2) for ma in range(7) for r in (0,1) for w in range(1,10)],95)
