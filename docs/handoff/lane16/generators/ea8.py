import itertools
S=open('/root/s/tx/ea7.cpp').read()
A='        SharedText_140EA60C0* pText = pPool->ppPages[nId >> 7][nId & 0x7F].pText;\n'; assert A in S
i=S.index(A)+len(A); j=S.index('        TextView_141083170 tName;\n',i)
E='pPool->ppPages[nId >> 7][nId & 0x7F].pText'
def gen():
    for a,b,c,p,q in itertools.product((0,1,2,3,4),(0,1,2),(0,1,2),(0,1),(0,1)):
        s=S
        if a==1: s=S[:i-len(A)]+S[i:].replace('(pText)','('+E+')',1).replace('(pText)','('+E+')',1)
        if a==2: s=S[:i]+S[i:].replace('(pText)','('+E+')',1)
        if a==3: s=S[:i]+S[i:].replace('Data_140EA60C0(pText)','Data_140EA60C0('+E+')',1)
        if a==4: s=S.replace(A,'        const NameSlot_140EA60C0& tSlot = pPool->ppPages[nId >> 7][nId & 0x7F];\n')[:].replace('(pText)','(tSlot.pText)')
        if b==1: s=s.replace('    Table_1407E7620* pTable = g_0000000141DE7250;\n    Pool_140EA60C0* pPool = g_0000000141DE8030;\n','    Pool_140EA60C0* pPool = g_0000000141DE8030;\n    Table_1407E7620* pTable = g_0000000141DE7250;\n')
        if b==2: s=s.replace('pPool->','g_0000000141DE8030->').replace('    Pool_140EA60C0* pPool = g_0000000141DE8030;\n','').replace('    Table_1407E7620* pTable = g_0000000141DE7250;\n','').replace('pTable,','g_0000000141DE7250,').replace('&pTable->','&g_0000000141DE7250->')
        if c==1: s=s.replace('for (unsigned long long n = nCount; n; --n,','for (unsigned int n = nCount; n; --n,')
        if c==2: s=s.replace('for (unsigned long long n = nCount; n; --n, ++pOut, ++pId)','for (unsigned int i = 0; i < nCount; ++i, ++pOut, ++pId)')
        if p: s=s.replace('unsigned int nIndex;','int nIndex;').replace('&nIndex,','(unsigned int*)&nIndex,').replace('(unsigned int)g_0000000141D38140','g_0000000141D38140')
        if q: s=s.replace('const int* pId = (const int*)tIds.pData;','const unsigned int* pId = (const unsigned int*)tIds.pData;')
        yield '%d%d%d%d%d'%(a,b,c,p,q),s
