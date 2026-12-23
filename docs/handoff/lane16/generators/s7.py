import sys,itertools; sys.path.insert(0,'/root/s/tx'); import s2
V='1407E4430'
A='            Index_%s tIndex = { (int)nIndex };\n            return tIndex;\n'%V; B='    Index_%s tIndex = { (int)nIndex };\n    return tIndex;\n'%V
def P(s): return s.replace('sub_0000000%s(const Entry'%V,'sub_0000000%s(Index_%s* pIndex, const Entry'%(V,V)).replace('Index_%s Table_%s::'%(V,V),'Index_%s* Table_%s::'%(V,V)).replace('    Index_%s sub_'%V,'    Index_%s* sub_'%V)
def gen():
    for k,s in s2.gen():
        if k[-1]!='c' or k[0] in '23' or k[4]!='1': continue
        yield k+'p',P(s.replace(A,'            pIndex->nIndex = (int)nIndex;\n            return pIndex;\n').replace(B,'    pIndex->nIndex = (int)nIndex;\n    return pIndex;\n'))
        # one named result
        n=s.replace(A,'            tIndex.nIndex = (int)nIndex;\n            return tIndex;\n').replace(B,'    tIndex.nIndex = (int)nIndex;\n    return tIndex;\n')
        yield k+'n',n.replace('    unsigned int nProbe = 0;\n','    Index_%s tIndex;\n    unsigned int nProbe = 0;\n'%V)
        # the result is the running index
        r=s.replace(A,'            return tIndex;\n').replace(B,'    return tIndex;\n').replace('unsigned int nIndex =','Index_%s tIndex;\n    tIndex.nIndex ='%V)
        a=r.index('tIndex.nIndex ='); r=r[:a]+r[a:].replace('nIndex = (nIndex + nProbe)','tIndex.nIndex = (tIndex.nIndex + nProbe)').replace('[nIndex]','[(unsigned int)tIndex.nIndex]')
        yield k+'r',r
        # a boolean
        b=s.replace(A,'            bFound = true;\n            break;\n').replace('    unsigned int nProbe = 0;\n','    bool bFound = false;\n    unsigned int nProbe = 0;\n').replace('    pSlots[nIndex] = tEntry;\n    ++nCount;\n','    if (!bFound)\n    {\n        pSlots[nIndex] = tEntry;\n        ++nCount;\n    }\n')
        yield k+'b',b
        yield k+'q',P(b.replace(B,'    pIndex->nIndex = (int)nIndex;\n    return pIndex;\n'))
