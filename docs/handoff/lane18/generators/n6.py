from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='14111F640'; s=open(f'{W}{v}/a0.cpp').read()
BD='''    EnterCriticalSection(&tLock);
    tCallbacks.Clear();
    LeaveCriticalSection(&tLock);
'''
G=f'''struct Guard_{v}
{{
    CRITICAL_SECTION& tSection;

    __forceinline Guard_{v}(CRITICAL_SECTION& t) : tSection(t) {{ EnterCriticalSection(&tSection); }}
    __forceinline ~Guard_{v}() {{ LeaveCriticalSection(&tSection); }}
}};

struct Owner_{v}
'''
i=s.index('            for (unsigned long long i = 0;'); j=s.index('        nSize = 0;',i); LOOP=s[i:j]
LS=[LOOP,LOOP.replace('Node* pNode = ppBuckets[i];\n                while (pNode)\n                {','for (Node* pNode = ppBuckets[i]; pNode;)\n                {'),
 LOOP.replace('pNode->~Node();\n                    sub_0000000140BB4BD0()->Free(pNode);','Release(pNode);')]
BS=[BD,f'    Guard_{v} tGuard(tLock);\n    tCallbacks.Clear();\n',f'    {{\n        Guard_{v} tGuard(tLock);\n        tCallbacks.Clear();\n    }}\n','    ClearCallbacks();\n']
n=0
for (li,l),b in itertools.product(enumerate(LS),BS):
    t=rep(rep(s,LOOP,l),BD,b).replace(f'struct Owner_{v}\n',G,1)
    if li==2: t=t.replace('    __forceinline void Clear()','''    static __forceinline void Release(Node* pNode)
    {
        pNode->~Node();
        sub_0000000140BB4BD0()->Free(pNode);
    }
    __forceinline void Clear()''',1)
    if 'ClearC' in b: t=t.replace(f'    void sub_0000000{v}(int nChannel);\n',f'    __forceinline void ClearCallbacks()\n    {{\n        Guard_{v} tGuard(tLock);\n        tCallbacks.Clear();\n    }}\n    void sub_0000000{v}(int nChannel);\n')
    w(v,f'b{n:02d}',t); n+=1
s1=open(f'{W}{v}/b01.cpp').read(); n=0
def add(t):
    global n
    w(v,f'd{n:02d}',t); n+=1
CB=f'    Guard_{v} tGuard(tLock);\n    tCallbacks.Clear();\n'
add(rep(s1,LOOP,LOOP.replace('for (unsigned long long i = 0; i < nBucketCount; ++i)','for (unsigned long long i = 0; i != nBucketCount; ++i)')))
add(rep(s1,LOOP,LOOP.replace('for (unsigned long long i = 0; i < nBucketCount; ++i)\n            {','unsigned long long i = 0;\n            while (i < nBucketCount)\n            {').replace('ppBuckets[i] = nullptr;','ppBuckets[i++] = nullptr;')))
add(rep(s1,LOOP,LOOP.replace('ppBuckets[i] = nullptr;','ppBuckets[i] = pNode;')))
add(rep(s1,CB,f'    Guard_{v} tGuard(tLock);\n    Map_{v}<CallbackNode_{v}>& tMap = tCallbacks;\n    tMap.Clear();\n'))
add(rep(s1,CB,f'    Guard_{v} tGuard(tLock);\n    Clear_{v}(tCallbacks);\n').replace(f'struct Guard_{v}\n',f'__forceinline void Clear_{v}(Map_{v}<CallbackNode_{v}>& tMap) {{ tMap.Clear(); }}\n\nstruct Guard_{v}\n',1))
R=f'    Remove_{v}(nChannel, 0x2362BECDC0000001ull);\n'
add(rep(s1,R,f'    {{\n        Key_1410F8740 tKey = {{ 0x2362BECDC0000001ull }};\n        Remove_{v}(nChannel, tKey);\n    }}\n').replace('unsigned long long nId)','const Key_1410F8740& tKey)').replace('            Key_1410F8740 tKey = { nId };\n',''))
add(rep(s1,LOOP,LOOP.replace('ppBuckets[i]','(*this)[i]')).replace('    __forceinline void Clear()','    Node*& operator[](unsigned long long n) { return ppBuckets[n]; }\n    __forceinline void Clear()',1))
add(rep(s1,LOOP,LOOP.replace('i < nBucketCount','i < Buckets()')).replace('    __forceinline void Clear()','    unsigned long long Buckets() const { return nBucketCount; }\n    __forceinline void Clear()',1))
add(rep(s1,'        if (ppBuckets)\n        {\n'+LOOP.rstrip(' '),'        if (ppBuckets)\n            ClearBuckets();\n#if 0\n{\n'+LOOP+'#endif\n').replace('#if 0\n{','#if 0') if 0 else s1)
add('// iblis: std:c++17\n'+s1)
v2='1411201C0'; q=open(f'{W}{v2}/a0.cpp').read()
i=q.index('struct Owned_'); j=q.index('struct Base_')
w(v2,'b0',q[:i]+'''struct Table_1411223D0;
struct Deleter_1411223D0
{
    void operator()(Table_1411223D0* pTable) const;   // 0x00000001411223D0
};
struct Owned_1411201C0 : Deleter_1411223D0
{
    Table_1411223D0* p;

    __forceinline ~Owned_1411201C0()
    {
        Table_1411223D0* pTable = p;
        if (pTable)
            (*this)(pTable);
    }
};
'''+q[j:])
b=open(f'{W}{v2}/b0.cpp').read()
O='''        Table_1411223D0* pTable = p;
        if (pTable)
            (*this)(pTable);
'''
for n_,x in enumerate(['''        if (p)
            Deleter_1411223D0()(p);
''','''        Table_1411223D0* pTable = p;
        if (pTable)
            Deleter_1411223D0()(pTable);
''','''        if (p)
            (*this)(p);
''','''        Deleter_1411223D0& tDeleter = *this;
        if (p != nullptr)
            tDeleter(p);
''']): w(v2,f'c{n_}',rep(b,O,x))
v='14111F640'
L=f'''struct Guard_{v}
{{
    CRITICAL_SECTION* pSection;

    __forceinline Guard_{v}(CRITICAL_SECTION& t) : pSection(&t) {{ EnterCriticalSection(pSection); }}
    __forceinline ~Guard_{v}() {{ LeaveCriticalSection(pSection); }}
}};
'''
i=s1.index(f'struct Guard_{v}'); j=s1.index(f'struct Owner_{v}'); 
w(v,'e0',s1[:i]+L+s1[j:])
CS=f'''struct Section_{v} : CRITICAL_SECTION
{{
    __forceinline void Enter() {{ EnterCriticalSection(this); }}
    __forceinline void Leave() {{ LeaveCriticalSection(this); }}
}};
'''
t=s1[:i]+CS+s1[j:].replace('CRITICAL_SECTION tLock;  ',f'Section_{v} tLock;')
w(v,'e1',rep(t,CB,'    tLock.Enter();\n    tCallbacks.Clear();\n    tLock.Leave();\n'))
# table with its lock as one member
T2=f'''struct LockedMap_{v}
{{
    Map_{v}<CallbackNode_{v}> tMap;         // 0x00
    char aUnknown18[0x20 - 0x18];
    CRITICAL_SECTION tLock;                 // 0x20

    __forceinline void Clear()
    {{
        BODY
    }}
}};

'''
own=s1[j:].replace(f'''    Map_{v}<CallbackNode_{v}> tCallbacks;   // 0x30
    char aUnknown48[0x50 - 0x48];
    CRITICAL_SECTION tLock;                 // 0x50
''',f'    LockedMap_{v} tCallbacks;         // 0x30\n').replace(CB,'    tCallbacks.Clear();\n')
assert 'LockedMap' in own
w(v,'e2',s1[:j]+T2.replace('BODY',f'Guard_{v} tGuard(tLock);\n        tMap.Clear();')+own)
w(v,'e3',s1[:i]+T2.replace('BODY','EnterCriticalSection(&tLock);\n        tMap.Clear();\n        LeaveCriticalSection(&tLock);')+own)
