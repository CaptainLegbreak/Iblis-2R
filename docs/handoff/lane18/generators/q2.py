from atom import w,W
import itertools,re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='141507120'; b=open(f'{W}{v}/a1.cpp').read()
R='''    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    return (nCounter / nFrequency) * 1000000000 + (nCounter % nFrequency) * 1000000000 / nFrequency;
'''
C='    const unsigned long long nCounter = tCounter.QuadPart;\n    const unsigned long long nFrequency = g_0000000141D1CA38();\n'
V=['    const unsigned long long nWhole = nCounter / nFrequency * 1000000000;\n    const unsigned long long nPart = nCounter % nFrequency * 1000000000 / nFrequency;\n    return nWhole + nPart;\n',
'    const unsigned long long nWhole = nCounter / nFrequency;\n    const unsigned long long nPart = nCounter % nFrequency;\n    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;\n',
'    const unsigned long long nPart = nCounter % nFrequency * 1000000000 / nFrequency;\n    return nCounter / nFrequency * 1000000000 + nPart;\n',
'    const unsigned long long nWhole = nCounter / nFrequency;\n    const unsigned long long nPart = (nCounter - nWhole * nFrequency) * 1000000000 / nFrequency;\n    return nWhole * 1000000000 + nPart;\n',
'    return (nCounter % nFrequency) * 1000000000 / nFrequency + (nCounter / nFrequency) * 1000000000;\n',
'    unsigned long long nTime = nCounter / nFrequency * 1000000000;\n    nTime += nCounter % nFrequency * 1000000000 / nFrequency;\n    return nTime;\n',
'    unsigned long long nTime = nCounter / nFrequency;\n    nTime *= 1000000000;\n    nTime += nCounter % nFrequency * 1000000000 / nFrequency;\n    return nTime;\n']
n=0
for x in V:
    for p in ('','// iblis: std:c++17\n'):
        w(v,f'b{n:02d}',p+rep(b,R,C+x)); n+=1
S='''    long long nState = g_0000000141F71B48;
    if (!nState)
        nState = TIME_GetNanoseconds() % 4294967291LL;
    unsigned long long nNext = (unsigned long long)nState * 279470273ULL % 4294967291ULL;
'''
for x in ('''    long long nState = g_0000000141F71B48 ? g_0000000141F71B48 : TIME_GetNanoseconds() % 4294967291LL;
    unsigned long long nNext = (unsigned long long)nState * 279470273ULL % 4294967291ULL;
''','''    unsigned long long nState = g_0000000141F71B48;
    if (nState == 0)
        nState = (unsigned long long)(TIME_GetNanoseconds() % 4294967291LL);
    unsigned long long nNext = nState * 279470273ULL % 4294967291ULL;
''','''    if (!g_0000000141F71B48)
        g_0000000141F71B48 = TIME_GetNanoseconds() % 4294967291LL;
    unsigned long long nNext = (unsigned long long)g_0000000141F71B48 * 279470273ULL % 4294967291ULL;
'''):
  for y in (None,V[0],V[1]):
    t=rep(b,S,x)
    if y: t=rep(t,R,C+y)
    w(v,f'b{n:02d}',t); n+=1
v='1412B3B10'; s=open(f'{W}{v}/a0.cpp').read(); n=0
s=re.sub(r'VanishingCheck\(.*?\);\n\s*','',s); s=re.sub(r'static __forceinline void VanishingCheck.*\n','',s)
w(v,'b0',s)
for f in ('38','58','70'):
    g=f'    __forceinline ::google::protobuf::uint32 field_{f}(int index) const {{ return field_{f}_.Get(index); }}'
    w(v,'c'+f,rep(s,g,g.replace(f'field_{f}_.Get(index)',f'*(field_{f}_.data() + index)')))
    w(v,'d'+f,rep(s,g,g.replace(f'field_{f}_.Get(index)',f'field_{f}_.data()[index]')))
    w(v,'e'+f,rep(s,f'this->field_{f}(i)',f'this->field_{f}_.Get(i)') )
    w(v,'f'+f,rep(s,f'for (int i = 0; i < this->field_{f}_size(); i++)',f'for (int i = 0; i < this->field_{f}_size(); ++i)') if f'field_{f}_size(); i++)' in s else rep(s,f'for (int i = 0; i < this->field_{f}_size(); ++i)',f'for (int i = 0; i < this->field_{f}_size(); i++)'))
