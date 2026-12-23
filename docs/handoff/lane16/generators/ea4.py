import itertools,sys; sys.path.insert(0,'/root/s/tx'); import ea2,ea,ea3
B=ea2.B
def gen():
    for i,l,t,v in itertools.product('nituw',ea2.LL,ea2.TT,(0,1,2)):
        if t=='y': continue
        s=B.replace(ea2.D0,ea3.H%(ea3.OUT['x']%ea3.IN[i])).replace(ea2.FT,ea2.TT[t]).replace(ea2.LP,ea2.LL[l])
        if t not in 'bc': s=s.replace('};\n\nstruct Value_140EA60C0',ea2.CT,1).replace('// Looks up each name',ea2.VF+'// Looks up each name',1)
        if l in 'jk': s=s.replace('*pOut = *pValue','pOut[i] = *pValue')
        if t=='M': s=s.replace('        SharedText_140EA60C0* pText = pPool->ppPages[nId >> 7][nId & 0x7F].pText;\n','')
        if v==1: s=s.replace('    const int* pId = (const int*)tIds.pData;\n','').replace('    Pool_140EA60C0* pPool = g_0000000141DE8030;\n','    Pool_140EA60C0* pPool = g_0000000141DE8030;\n    const int* pId = (const int*)tIds.pData;\n')
        if v==2: s=s.replace('    const int* pId = (const int*)tIds.pData;\n','    const int* pId;\n').replace('n = nCount; n;','n = (pId = (const int*)tIds.pData, nCount); n;').replace('unsigned int i = 0;','unsigned int i = (pId = (const int*)tIds.pData, 0);')
        yield i+l+t+str(v),s
