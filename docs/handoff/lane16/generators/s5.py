V='1407E4430'
def gen():
    T='struct Index_%s\n{\n    int nIndex;\n'%V
    B='    Index_%s tIndex = { (int)nIndex };\n    return tIndex;\n'%V
    R=['return Index_X{ (int)nIndex };','return { (int)nIndex };','Index_X t;\n    t.nIndex = (int)nIndex;\n    return t;','return Index_X((int)nIndex);','Index_X t((int)nIndex);\n    return t;','return Make_X(nIndex);','Index_X t;\n    t.Set(nIndex);\n    return t;','return (int)nIndex;','return nIndex;','return (const Index_X&)nIndex;']
    C=['','    __forceinline Index_X(int n) : nIndex(n) {}\n','    __forceinline Index_X() {}\n    __forceinline Index_X(int n) { nIndex = n; }\n','    __forceinline Index_X() {}\n    __forceinline Index_X(unsigned int n) : nIndex((int)n) {}\n    __forceinline Index_X(const Index_X& t) : nIndex(t.nIndex) {}\n    __forceinline void Set(int n) { nIndex = n; }\n','    __forceinline Index_X(unsigned int n) : nIndex((int)n) {}\n    __forceinline Index_X(const Index_X& t) { nIndex = t.nIndex; }\n','    __forceinline Index_X() : nIndex(-1) {}\n    __forceinline Index_X(int n) : nIndex(n) {}\n    __forceinline ~Index_X() {}\n','    __forceinline Index_X() {}\n    Index_X(int n);\n    Index_X(const Index_X& t);\n']
    for f in 'gf':
        S=open('/tmp/b44%s.cpp'%f).read(); assert B in S and T in S
        for ci,c in enumerate(C):
            for b,y in enumerate(R):
                for std in (0,1):
                    t=S.replace(B,'    '+y+'\n').replace(T,T+'\n'+c if c else T)
                    if 'Make_X' in t: t=t.replace('struct Table_%s\n'%V,'__forceinline Index_X Make_X(unsigned int n)\n{\n    Index_X t;\n    t.nIndex = (int)n;\n    return t;\n}\nstruct Table_%s\n'%V,1)
                    if std: t='// iblis: std:c++17\n'+t
                    yield '%s%d%d%d'%(f,ci,b,std),t.replace('_X','_'+V)
