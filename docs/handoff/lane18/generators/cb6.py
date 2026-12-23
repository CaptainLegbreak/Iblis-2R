from atom import w,W
v='14113C150'; s=open(f'{W}{v}/a0.cpp').read()
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
A="nMethod, pTarget, new Handler"
al="return GetAllocator()->Allocate(nSize, 0x10);"
import itertools
X=[None,'nullptr','pChannel','(void*)nChannel','(void*)nService','(void*)(((unsigned long long)nService << 32) | 0x80000000u | nMethod)']
Y=[al,"IAllocator* pAllocator = GetAllocator(); return pAllocator->Allocate(nSize, 0x10);","void* p = GetAllocator()->Allocate(nSize, 0x10); return p;"]
n=0
for x,y in itertools.product(X,Y):
    t=s if x is None else rep(s,A,f"nMethod, {x}, new Handler"); t=rep(t,al,y); w(v,f'b{n:02d}',t); n+=1
B=f'''        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_{v}(pVtbl, nService, nMethod, tCallback));
'''
for body in (f'''        if (Target_1410F8740* pTarget = pChannel->GetTarget())
        {{
            Handler_{v}* pHandler = new Handler_{v}(pVtbl, nService, nMethod, tCallback);
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, pHandler);
        }}
''',f'''        Target_1410F8740* pTarget = pChannel->GetTarget();
        if (pTarget)
        {{
            const unsigned long long nId = ((unsigned long long)nService << 32) | 0x80000000u | nMethod;
            Handler_{v}* pHandler = new Handler_{v}(pVtbl, nService, nMethod, tCallback);
            sub_000000014114D8B0(pTarget, nId, pTarget, pHandler);
        }}
'''):
    w(v,f'b{n:02d}',rep(s,B,body)); n+=1
n=30
al2="IAllocator* pAllocator = GetAllocator(); auto pfnAlloc = (*(void* (***)(IAllocator*, unsigned long long, unsigned long long))pAllocator)[1]; return pfnAlloc(pAllocator, nSize, 0x10);"
for x in X+['pHandler']:
    t=s.replace(B,f'''        if (Target_1410F8740* pTarget = pChannel->GetTarget())
        {{
            Handler_{v}* pHandler = new Handler_{v}(pVtbl, nService, nMethod, tCallback);
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, {x or 'pTarget'}, pHandler);
        }}
''')
    w(v,f'b{n}',t); n+=1; w(v,f'b{n}',rep(t,al,al2)); n+=1
