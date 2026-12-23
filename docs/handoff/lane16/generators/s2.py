import sys; sys.path.insert(0,'/root/s/tx'); import s1
S=open(s1.Q+'1407E73C0/candidate.cpp').read()
def gen():
    D='unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0\n'
    i=S.index('// 0x00000001407E73C0\n')+len('// 0x00000001407E73C0\n')
    P=S[:i]+'__declspec(noinline) '+S[i:]
    for k,s in s1.gen():
        assert D in s
        yield k+'c',s.replace(D,'')[:0]+(P+s.replace(D,'')if '#include' not in P else P+s.replace(D,''))
        yield k+'n',s.replace(D,'__declspec(noalias) '+D)
