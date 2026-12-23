import itertools
V='1407E4430'
T='struct Index_%s\n{\n    int nIndex;\n'%V
def gen():
    for f in 'gc':
        S=open('/tmp/b44%s.cpp'%f).read()
        h='Index_%s Table_%s::sub_0000000%s(const Entry_%s& tEntry)\n'%(V,V,V,V); a=S.index(h)
        cm=S.rindex('// Puts an entry',0,a)
        d='    Index_%s sub_0000000%s(const Entry_%s& tEntry);\n'%(V,V,V); assert d in S
        bd=S[a+len(h):]
        for (ti,ty),(oi,o),(hi,hs),ci in itertools.product(enumerate(['Index_X','int','unsigned int','bool']),enumerate(['return Insert(@);','Index_X t = Insert(@);\n    return t;','const Index_X& t = Insert(@);\n    return t;','Index_X t;\n    t.nIndex = Insert(@);\n    return t;','return { (int)Insert(@) };']),enumerate([0,1]),(0,1,2)):
            if (ti==0)!=(oi<3): continue
            if ti==3: continue
            b=bd
            if ti: b=b.replace('Index_%s tIndex = { (int)nIndex };'%V,'').replace('return tIndex;','return nIndex;')
            pre='';arg='tEntry'; par='const Entry_X& tEntry'
            if hs:
                m='    unsigned int nIndex = Hash_%s(tEntry.tKey.pShared) & (nCapacity - 1);\n'%V
                if m not in b: continue
                b=b.replace(m,'    unsigned int nIndex = nHash & (nCapacity - 1);\n'); par+=', unsigned int nHash'; arg+=', Hash_X(tEntry.tKey.pShared)'
            t=S[:cm]+S[cm:a]+h+'{\n    '+o.replace('@',arg)+'\n}\n'
            t=t.replace(d,'    __forceinline '+ty+' Insert('+par+')\n'+''.join('    '+l+'\n' if l else '' for l in b.split('\n'))+d)
            if ci: t=t.replace(T,T+['','\n    __forceinline Index_X() {}\n    __forceinline Index_X(int n) : nIndex(n) {}\n    __forceinline Index_X(const Index_X& t) : nIndex(t.nIndex) {}\n','\n    __forceinline Index_X() {}\n    __forceinline Index_X(int n) : nIndex(n) {}\n    __forceinline ~Index_X() {}\n'][ci])
            yield '%s%d%d%d%d'%(f,ti,oi,hi,ci),t.replace('_X','_'+V)
