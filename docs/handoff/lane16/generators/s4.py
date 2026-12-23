import sys; sys.path.insert(0,'/root/s/tx'); import s2
V='1407E4430'
A='            Index_%s tIndex = { (int)nIndex };\n            return tIndex;\n'%V; B='    Index_%s tIndex = { (int)nIndex };\n    return tIndex;\n'%V
def gen():
    seen=set()
    for k,s in s2.gen():
        if k[-1]!='c' or k[0] in '23' or k[4]!='1': continue
        g=s.replace(A,'            goto Found;\n').replace(B,'Found:\n'+B)
        yield k+'g',g
        # Find as an inline member
        i=s.index('    const unsigned int nMask' ) if s.index('{\n    ',s.index('Index_%s Table_'%V))>0 else 0
        a=s.index('{\n',s.index('Index_%s Table_%s::'%(V,V)))+2; b=s.index('    pSlots[nIndex] = tEntry;\n')
        find=s[a:b].replace(A,'            return true;\n').replace('unsigned int nIndex =','nIndex =')
        for r in(0,1):
            m='''
    // Looks for an entry: tells whether it's there, and where it is or would go.
    __forceinline bool Find(const Entry_X& tEntry, unsigned int& nIndex) const
    {
'''.replace('X',V)+''.join('    '+l+'\n' for l in find.split('\n') if l)+'        return false;\n    }\n'
            t=s[:a]+'    unsigned int nIndex;\n    if (!Find(tEntry, nIndex))\n    {\n        pSlots[nIndex] = tEntry;\n        ++nCount;\n    }\n'+(B if r==0 else '    return { (int)nIndex };\n')+'}\n'
            t=t.replace('\n    Index_%s sub_00000001407E4430('%V,m+'\n    Index_%s sub_00000001407E4430('%V,1)
            yield k+'f%d'%r,t
