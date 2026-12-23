import itertools
V='1407E4430'
T='struct Index_%s\n{\n    int nIndex;\n'%V
B='    Index_%s tIndex = { (int)nIndex };\n    return tIndex;\n'%V
def gen():
    S=open('/tmp/b44g.cpp').read()
    C=['','    __forceinline Index_X() {}\n    __forceinline Index_X(int n) : nIndex(n) {}\n    __forceinline Index_X(const Index_X& t) : nIndex(t.nIndex) {}\n','    __forceinline Index_X() {}\n    __forceinline Index_X(int n) : nIndex(n) {}\n    __forceinline Index_X(const Index_X& t) : nIndex(t.nIndex) {}\n    __forceinline Index_X& operator=(const Index_X& t) { nIndex = t.nIndex; return *this; }\n    __forceinline ~Index_X() {}\n','    __forceinline Index_X() {}\n    __forceinline Index_X(int n) : nIndex(n) {}\n    __forceinline Index_X& operator=(const Index_X& t) { nIndex = t.nIndex; return *this; }\n']
    a=S.index('unsigned int nIndex ='); 
    R=S[:a]+'Index_X tIndex;\n    tIndex.nIndex ='+S[a+len('unsigned int nIndex ='):].replace('nIndex = (nIndex + nProbe)','tIndex.nIndex = (tIndex.nIndex + nProbe)').replace('[nIndex]','[(unsigned int)tIndex.nIndex]')
    F={'r':R.replace(B,'    return tIndex;\n'),'r1':R.replace(B,'    Index_X tResult = tIndex;\n    return tResult;\n'),'r2':R.replace(B,'    Index_X tResult;\n    tResult = tIndex;\n    return tResult;\n'),'r3':R.replace(B,'    return Index_X(tIndex);\n'),
     'n0':S.replace(B,'    Index_X tResult;\n    tResult = Index_X{ (int)nIndex };\n    return tResult;\n'),
     'n1':S.replace(B,'    const int n = (int)nIndex;\n    Index_X tResult;\n    tResult.nIndex = n;\n    return tResult;\n'),
     'top':S.replace(B,'    tResult.nIndex = (int)nIndex;\n    return tResult;\n').replace('    const unsigned int nMask','    Index_X tResult;\n    const unsigned int nMask') ,
     'top2':S.replace(B,'    tResult.nIndex = (int)nIndex;\n    return tResult;\n').replace('    unsigned int nProbe','    Index_X tResult;\n    unsigned int nProbe') ,
     'top3':S.replace(B,'    tResult = Index_X{ (int)nIndex };\n    return tResult;\n').replace('    unsigned int nProbe','    Index_X tResult;\n    unsigned int nProbe') ,
     'ex':S.replace(B,'    return tResult;\n').replace('            goto Found;','            {\n                tResult.nIndex = (int)nIndex;\n                goto Found;\n            }').replace('    ++nCount;\nFound:','    ++nCount;\n    tResult.nIndex = (int)nIndex;\nFound:').replace('    unsigned int nProbe','    Index_X tResult;\n    unsigned int nProbe')}
    # insert before count, etc
    for (k,f),(ci,c),bf in itertools.product(F.items(),enumerate(C),(0,1,2)):
        t=f.replace(T,T+'\n'+c if c else T)
        if bf==1: t=t.replace('int nIndex;\n','unsigned int nIndex;\n',1)
        if bf==2: t=t.replace(T,'template<int N>\nstruct IndexT_X\n{\n    int nIndex;\n};\nstruct Index_X : IndexT_X<0>\n{\n').replace(' : nIndex(n) {}',' { nIndex = n; }').replace(' : nIndex(t.nIndex) {}',' { nIndex = t.nIndex; }')
        yield '%s-%d%d'%(k,ci,bf),t.replace('_X','_'+V)
