import itertools,sys; sys.path.insert(0,'/root/s/tx'); import e9
B=dict(e9.gen())['anaa'] if isinstance(next(e9.gen()),tuple) else None
CALL='    NameId_1407E9270 t;\n    sub_00000001407E6720(&t, s, n);\n    return t;\n'
IF='''    int n;
    const char* s;
    if (p)
    {
        %s
    }
    else
    {
        %s
    }
'''
N='n = p->nLength & 0x3FFFFFFF;'; 
S1='s = p->aNear;\n        if (p->nLength < 0)\n            s = *(const char* const*)s;'; S2='s = p->nLength < 0 ? p->pFar : p->aNear;'; S3='s = p->Data();'
F={}
for a,(x,y) in {'ns1':(N,S1),'s1n':(S1,N),'ns2':(N,S2),'s2n':(S2,N)}.items():
    for z,w in {'N':'n = 0;\n        s = nullptr;','S':'s = nullptr;\n        n = 0;'}.items(): F[a+z]=IF%(x+'\n        '+y,w)
for z in('int n = 0;\n    const char* s = nullptr;','const char* s = nullptr;\n    int n = 0;'):
    for a,(x,y) in {'ns1':(N,S1),'s1n':(S1,N),'ns2':(N,S2)}.items(): F['i'+a+z[0]]='    %s\n    if (p)\n    {\n        %s\n        %s\n    }\n'%(z,x,y)
F['nD']='    const int n = Length();\n    const char* s = Data();\n'
F['Dn']='    const char* s = Data();\n    const int n = Length();\n'
F['n3D']='    int n = 0;\n    const char* s = Data();\n    if (p)\n        n = p->nLength & 0x3FFFFFFF;\n'
F['D3']='    int n = p ? p->nLength & 0x3FFFFFFF : 0;\n    const char* s = nullptr;\n    if (p)\n    {\n        const char* q = p->aNear;\n        if (p->nLength < 0)\n            q = *(const char* const*)q;\n        s = q;\n    }\n'
OLD=B[B.index('__forceinline NameId_1407E9270 Text_1407E9270::Id() const'):B.index('// Makes the name ids')]
def make(a,b):
    f=lambda nm,k:'__forceinline NameId_1407E9270 Text_1407E9270::%s() const\n{\n%s%s}\n'%(nm,F[k],CALL)
    s=B.replace(OLD,f('Id',a)+f('Id2',b)+'\n').replace('Id() const;','Id() const;\n    __forceinline NameId_1407E9270 Id2() const;')
    i=s.index('    for (unsigned int i = 0; i < pThis->tIds.nSize'); return s[:i]+s[i:].replace('.Id()','.Id2()')
def gen():
    for a in F: yield a+'/nD',make(a,'nD')
    for b in F: yield 'nD/'+b,make('nD',b)
if __name__=='__main__': 
    print(make(sys.argv[1],sys.argv[2]),end='')
