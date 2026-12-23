import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import r1,r2,r3
TR=['''// Takes the line ends off the end of a text of n characters.
@I@ void Trim_X(char* sz, unsigned long n)
{
    while (n != 0)
    {
        --n;
        if (sz[n] != '\\n' && sz[n] != '\\r')
            break;
        sz[n] = 0;
    }
}
''','''// Takes the line ends off the end of a text of n characters.
@I@ void Trim_X(char* sz, unsigned long n)
{
    while (n != 0)
    {
        --n;
        const char c = sz[n];
        if (c != '\\n' && c != '\\r')
            return;
        sz[n] = 0;
    }
}
''','''// Takes the line ends off the end of a text of n characters.
@I@ void Trim_X(char* sz, unsigned long n)
{
    for (unsigned long i = n; i-- != 0 && (sz[i] == '\\n' || sz[i] == '\\r');)
        sz[i] = 0;
}
''']
F='''
// The system's words for the last error, without the line ends after them.
// 0x0000000140808E10
Text_X sub_0000000140808E10()
{
    char* szMessage;
    @L@
    if (szMessage)
    {
        Trim_X(szMessage, n);
        @T@
        LocalFree(szMessage);
        return tText;
    }
    return Text_X();
}
'''
def G():
    for (d,dt),(li,l),(ti,t),r,i in itertools.product(enumerate(r1.DT),enumerate(TR),enumerate(r3.T),(0,1),(0,1)):
        s=r1.head('X')+r3.IMP+r1.REF.replace('@MC@',r1.MC[2]).replace('@DT@',dt)+r3.MK2+l.replace('@I@',['static inline','__forceinline'][i])+F.replace('@L@',r3.L[r]).replace('@T@',t.replace('\n','\n    '))
        for c in (0,1):
            yield '%d%d%d%d%d%d'%(d,li,ti,r,i,c),(s if c else s.replace('// iblis: std:c++17\n','')).replace('_X','_140808E10')
def gen():
    for k,x in r2.gen(G=G()):
        if k.endswith('pq'): yield k,x
    yield from G()
