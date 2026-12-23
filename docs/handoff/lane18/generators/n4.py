from atom import w,W
v='1410F13F0'; s=open(f'{W}{v}/a0.cpp').read()
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
G=f'''    {{
        Lock_{v} tLock(tObjectLock);
        Object_1410F3F00* pKept = pObject;
        sub_0000000141135EF0(pKept);
        sub_00000001411362C0(pKept->tMember);
    }}
'''
E='''    EnterCriticalSection(&tObjectLock);
    Object_1410F3F00* pKept = pObject;
    sub_0000000141135EF0(pKept);
    sub_00000001411362C0(pKept->tMember);
    LeaveCriticalSection(&tObjectLock);
'''
a=rep(s,G,E); w(v,'c0',a)
b=a
for x in ('Second','First'):
    b=rep(b,f'''    {{
        Lock_{v} tLock(t{x}Lock);
        t{x}.Clear();
    }}
''',f'''    EnterCriticalSection(&t{x}Lock);
    t{x}.Clear();
    LeaveCriticalSection(&t{x}Lock);
''')
w(v,'c1',b); w(v,'c2',rep(b,E,G))
w(v,'c3',b.replace('    Object_1410F3F00* pKept = pObject;\n    sub_0000000141135EF0(pKept);\n    sub_00000001411362C0(pKept->tMember);\n','    pObject->Clear();\n').replace('''    unsigned char tMember[8];               // 0x20
};''','''    unsigned char tMember[8];               // 0x20
    __forceinline void Clear()
    {
        sub_0000000141135EF0(this);
        sub_00000001411362C0(tMember);
    }
};'''))
