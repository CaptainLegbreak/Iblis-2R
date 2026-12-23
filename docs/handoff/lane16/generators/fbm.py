import re,itertools
s=open('/root/s/eq/fbB.cpp').read()
P='    __forceinline Binding_141083170() : pUnpack(nullptr), nIndex(-1) { pFunction = nullptr; }\n'
s=s.replace(re.search(r'    __forceinline Binding_141083170\(\).*\n',s)[0],P)
def same(x,fn,which):
    """makes the uses with the given numbers take the first form"""
    U=re.compile(r'\(void\*\)\((?:\w[\w ]*?\**) \(\*\)\((?:[^()]|\([^()]*\)|\((?:[^()]|\([^()]*\))*\))*\)\)&sub_0+%s\b'%fn); L=U.findall(x)
    k=[0]
    def f(m): k[0]+=1; return L[which[k[0]-1]] if which[k[0]-1] is not None else m[0]
    return U.sub(f,x) if len(L)==len(which) else (_ for _ in ()).throw(Exception((fn,len(L))))
def gen():
    yield 'o',s
    yield 'BA0',same(s,'1408B6BA0',[0,0])
if __name__=='__main__':
    for l,x in gen(): print(l)
    for f in ('1408B6BB0','1408B6BA0'): print(re.findall(r'.*sub_0+%s.*'%f,s))
