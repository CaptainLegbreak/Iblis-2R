S=open('/tmp/b44.cpp').read(); V='1407E4430'
A='            Index_%s tIndex = { (int)nIndex };\n            return tIndex;\n'%V; B='    Index_%s tIndex = { (int)nIndex };\n    return tIndex;\n'%V
assert A in S and B in S
def gen():
    T='struct Index_%s\n{\n    int nIndex;\n'%V
    R=['return Index_X{ (int)nIndex };','return { (int)nIndex };','Index_X t;\n            t.nIndex = (int)nIndex;\n            return t;','return Index_X((int)nIndex);','Index_X t((int)nIndex);\n            return t;','goto Found;','return Make_X(nIndex);','Index_X t;\n            t.Set(nIndex);\n            return t;']
    C=['','\n    __forceinline Index_X(int n) : nIndex(n) {}\n','\n    __forceinline Index_X() {}\n    __forceinline Index_X(int n) { nIndex = n; }\n','\n    __forceinline Index_X() {}\n    __forceinline Index_X(unsigned int n) : nIndex((int)n) {}\n    __forceinline Index_X(const Index_X& t) : nIndex(t.nIndex) {}\n    __forceinline void Set(int n) { nIndex = n; }\n']
    for ci,c in enumerate(C):
        for a,x in enumerate(R):
            for b,y in enumerate(R):
                if y.startswith('goto'): continue
                t=S.replace(A,'            '+x+'\n').replace(B,('Found:\n' if 'goto' in x else '')+'    '+y.replace('\n        ','\n')+'\n').replace(T,T+c)
                if 'Make_X' in t: t=t.replace('struct Table_%s\n'%V,'__forceinline Index_X Make_X(unsigned int n)\n{\n    Index_X t;\n    t.nIndex = (int)n;\n    return t;\n}\nstruct Table_%s\n'%V,1)
                yield 'c%d%d%d'%(ci,a,b),t.replace('_X','_'+V)
    yield 'ret',S.replace('Index_%s sub_0'%V,'Index_%s& sub_0'%V)
    U=S.replace(A,'            break;\n').replace('    pSlots[nIndex] = tEntry;\n    ++nCount;\n','    if (pSlots[nIndex].nState != 0)\n    {\n        pSlots[nIndex] = tEntry;\n        ++nCount;\n    }\n')
    yield 'brk',U
    W=S
