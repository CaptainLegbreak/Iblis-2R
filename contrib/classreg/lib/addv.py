import sys; _w=sys.argv[1:]; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from full3 import *
RN=lambda c:[re.sub(r'\b(r(si|di|bx|bp|1[2-5])|e(si|di|bx|bp)|r1[2-5]d)\b','R',re.sub(r'\[(rsp|rbp|r11)[^\]]*\]','[S]',x)) for x in c]
def split(t):
    a=t.index('    unsigned int nCount = tOther.tEntries.nSize;\n',t.index('MemberInfo::ApplyHere(')); b=t.index('    if (tOther.nFlags & 4)\n',a); return t[:a],t[a:b],t[b:]
ADD='''
    int Add(const Entry& tEntry)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return -1;
            }
            if (!sub_0000000140816520((Array_140816520*)this, nGrow))
                return -1;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Entry(tEntry);
        return nIndex;
    }
'''
CALL='''    unsigned int nCount = tOther.tEntries.nSize;
    if (nCount)
    {
        EntryArray& tMine = pOwn->tEntries;
        unsigned int nTotal = tMine.nSize + nCount;
        if (nTotal > tMine.nCapacity)
            sub_0000000140816520((Array_140816520*)&tMine, nTotal);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);
            tMine.Add(tEntry);
        }
    }
'''
def withadd(t,add,call):
    a,m,z=split(t); s=a+call+z
    k='    void PushBack(const Entry& tEntry)\n'; assert k in s
    return s.replace(k,add.strip('\n')+'\n'+k,1)
def ev(V,L,show=0):
    O=mass.orig(V); R=[]
    for n,t in L:
        try: c=mass.code(V,[t])[0]; R.append((mass.diff(RN(O),RN(c)),mass.diff(O,c),n,t))
        except SystemExit as e: print(n,str(e)[-250:])
    R.sort(key=lambda r:r[:2]); return R
if __name__=='__main__':
    V=int(_w[0],16); t=open('work/%X/draft.cpp'%V).read()
    A={'add':ADD,'fi':ADD.replace('    int Add','    __forceinline int Add'),'inl g':ADD.replace('return -1;','return g_0000000141D38140;')}
    C={'c':CALL,'cd':CALL.replace('Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);\n            tMine.Add(tEntry);','tMine.Add(tOther.tEntries.pData[i]);'),'cc':CALL.replace('Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);','Entry tEntry(tOther.tEntries.pData[i]);'),
    'ct':CALL.replace('Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);\n            tMine.Add(tEntry);','tMine.Add(Entry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue));')}
    L=[('0',t)]
    for an,a in A.items():
        for cn,c in C.items():
            s=withadd(t,a,c)
            if 'g_0000000141D38140' in a: s=s.replace('struct EntryArray\n','extern int g_0000000141D38140;   // 0x0000000141D38140\nstruct EntryArray\n',1)
            L.append((an+' '+cn,s))
    R=ev(V,L)
    for r in R: print(r[:3])
    open('work/%X/ad.cpp'%V,'w').write(R[0][3])
def show(V,t,k=60):
    O=mass.orig(V); c=mass.code(V,[t])[0]; print(mass.sdiff(RN(O),RN(c))[:4000])
