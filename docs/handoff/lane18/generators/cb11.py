from atom import w,W
v='141120780'; s=open(f'{W}{v}/a0.cpp').read()
C=v+'C'
i=s.index(f'            CallableInfo_{C} tInfo;'); j=s.index('            pHeld->CopyTo(pWhere);\n',i); OLD=s[i:j]
H=f'            CallableInfo_{C} tInfo;\n            pHeld->GetInfo(&tInfo);\n'
def pick(sz): return f'''    __forceinline void* Pick(const CallableInfo_{C}& tInfo)
    {{
        {sz}
    }}
'''
cond='tInfo.bInline && nSize <= sizeof(aStorage) && tInfo.nAlign <= 8'
P={
'p0':pick(f'''const unsigned long long nSize = tInfo.nSize;
        if ({cond})
            return this;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
        if (pMemory != this)
            nValue = (unsigned long long)pMemory | 1;
        return pMemory;'''),
'p1':pick(f'''const unsigned long long nSize = tInfo.nSize;
        void* pWhere;
        if ({cond})
            pWhere = this;
        else
        {{
            pWhere = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
            if (pWhere != this)
                nValue = (unsigned long long)pWhere | 1;
        }}
        return pWhere;'''),
}
k=s.index(f'    __forceinline Callback_{v}(const Callback_{v}& tOther)')
for n,p in P.items():
    w(v,'c_'+n,s[:k]+p+s[k:].replace(OLD,H+'            void* pWhere = Pick(tInfo);\n'))
    w(v,'c_'+n+'d',s[:k]+p+s[k:].replace(OLD+'            pHeld->CopyTo(pWhere);\n',H+'            pHeld->CopyTo(Pick(tInfo));\n'))
Q={
'q0':'''            void* pWhere = this;
            if (!(%s))
            {
                pWhere = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
                if (pWhere != this)
                    nValue = (unsigned long long)pWhere | 1;
            }
'''%cond,
'q1':'''            void* pWhere = (%s) ? this : sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
            if (pWhere != this)
                nValue = (unsigned long long)pWhere | 1;
'''%cond,
'q2':'''            void* pWhere;
            if (%s)
                pWhere = this;
            else
            {
                pWhere = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
                if (pWhere != this)
                    nValue = (unsigned long long)pWhere | 1;
            }
'''%cond}
for n,p in Q.items(): w(v,'c_'+n,s.replace(OLD,H+'            const unsigned long long nSize = tInfo.nSize;\n'+p))
import glob
CT='pHeld->CopyTo(pWhere);'
for f in list(P)+list(Q):
    t=open(f'{W}{v}/c_{f}.cpp').read()
    w(v,f'e_{f}',t.replace(CT,'auto* pVtbl = *(void (***)(const void*, void*))pHeld; pVtbl[4](pHeld, pWhere);'))
w(v,'e_base',s.replace(CT,'auto* pVtbl = *(void (***)(const void*, void*))pHeld; pVtbl[4](pHeld, pWhere);'))
