from atom import w,W
v='14106D110'; s=open(f'{W}{v}/a0.cpp').read()
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
G=f'''    {{
        Lock_{v} tLock(tObjectLock);
        Object_14106FC20* pKept = pObject;
        sub_00000001410B18B0(pKept);
        sub_00000001410B1C80(pKept->tMember);
    }}
'''
E='''    EnterCriticalSection(&tObjectLock);
    Object_14106FC20* pKept = pObject;
    sub_00000001410B18B0(pKept);
    sub_00000001410B1C80(pKept->tMember);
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
w(v,'c3',b.replace('    Object_14106FC20* pKept = pObject;\n    sub_00000001410B18B0(pKept);\n    sub_00000001410B1C80(pKept->tMember);\n','    pObject->Clear();\n').replace('''    unsigned char tMember[8];               // 0x20
};''','''    unsigned char tMember[8];               // 0x20
    __forceinline void Clear()
    {
        sub_00000001410B18B0(this);
        sub_00000001410B1C80(tMember);
    }
};'''))
