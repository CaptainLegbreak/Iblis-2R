import itertools,sys; sys.path.insert(0,'/root/s/tx'); import h1
S=dict(h1.gen())['0000']
D='                --it.pNode->nUses;\n'; U='tName.HasText() && it.pNode->nUses == 0'
F='    int nUses;                              // 0x38\n'
for x in(D,U,F): assert x in S,x
def gen():
    M=F+'''    void Drop() { --nUses; }
    bool Unused() const { return nUses == 0; }
    bool Unused2() const { int n = 0; if (nUses == 0) n = 1; return n != 0; }
    int Uses() const { return nUses; }
    const int& UsesRef() const { return nUses; }
'''
    Ds=[D,'                it.pNode->nUses -= 1;\n','                it.pNode->nUses += -1;\n','                it.pNode->Drop();\n','                it.pNode->nUses = it.pNode->nUses - 1;\n','                it.pNode->nUses--;\n']
    Us=[U,'tName.HasText() && it.pNode->Unused()','tName.HasText() && it.pNode->Unused2()','tName.HasText() && !it.pNode->Uses()','tName.HasText() && it.pNode->UsesRef() == 0','tName.HasText() && it.pNode->nUses <= 0 && it.pNode->nUses >= 0']
    Fs=['int nUses','unsigned int nUses','long nUses','long nUses:32','unsigned int nUses:32','std::atomic<int> nUses']
    for (di,d),(ui,u),(fi,f),k in itertools.product(enumerate(Ds),enumerate(Us),enumerate(Fs),(0,1)):
        if fi in(3,4,5) and ui==4: continue
        if fi==5: continue
        m=M
        if fi in (3,4): m=m.replace('    const int& UsesRef() const { return nUses; }\n','')
        if fi in (1,2): m=m.replace('const int& UsesRef','const %s& UsesRef'%f.split(' nU')[0])
        s=S.replace(F,m.replace('int nUses; ',f+'; ')).replace(U,u).replace(D,d)
        if k: s=s.replace('        for (; !it.AtEnd(); it.Next())\n        {\n','        for (; !it.AtEnd(); it.Next())\n        {\n            Node_140F3D0C0* const pNode = it.pNode;\n').replace('--it.pNode->','--pNode->').replace('                it.pNode->','                pNode->')
        yield '%d%d%d%d'%(di,ui,fi,k),s
