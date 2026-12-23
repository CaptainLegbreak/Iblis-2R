from atom import w,W
v='1410F0E70'; s=open(f'{W}{v}/a1.cpp').read()
def rep(s,a,b,c=1):
    assert a in s,a[:80]
    return s.replace(a,b)
i=s.index(f'    __forceinline Callback_{v}(const Callback_{v}& tOther)'); j=s.index('// The handler object'); C=s[i:j]
print(C)
V={}
V['base']=s
# copy in a member, called from the constructor
b=C[C.index('{\n')+2:C.rindex('    }\n};')]
V['cp']=s[:i]+f'''    __forceinline Callback_{v}(const Callback_{v}& tOther)
    {{
        nValue = 1;
        CopyFrom(tOther);
    }}
    __forceinline void CopyFrom(const Callback_{v}& tOther)
    {{
{b.replace("        nValue = 1;"+chr(10),"")}    }}
}};

'''+s[j:]
S=f"Subscribe_{v}(int nChannel, const void* pVtbl, const Function_{v}& tCallback)"
V['val']=rep(s,S,S.replace(f"const Function_{v}& tCallback",f"Function_{v}&& tCallback"))
import re
def loc(t):
    n=[0]
    def f(m):
        n[0]+=1
        return f"    {{\n        const Function_{v} tCallback{n[0]}{m[4]};\n        Subscribe_{v}<{m[1]}>({m[2]}, {m[3]}, tCallback{n[0]});\n    }}\n"
    return re.sub(rf"    Subscribe_{v}<(.*?)>\((GetChannelId\(\)), (g_\w+), Function_{v}(\(.*\))\);\n",f,t)
V['loc']=loc(s); V['cploc']=loc(V['cp'])
V['info']=rep(s,f'CallableInfo_{v}C tInfo;\n',f'CallableInfo_{v}C tInfo = {{}};\n')
for k,t in V.items(): w(v,'b_'+k,t)
R=s.replace(f"    virtual void GetInfo(CallableInfo_{v}C* pInfo) const;","    virtual CallableInfo_%sC GetInfo() const;"%v)
assert R!=s
O=f"            CallableInfo_{v}C tInfo;\n            pHeld->GetInfo(&tInfo);\n"
w(v,'b_r1',rep(R,O,f"            const CallableInfo_{v}C tInfo = pHeld->GetInfo();\n"))
w(v,'b_r2',rep(R,O,f"            CallableInfo_{v}C tInfo = pHeld->GetInfo();\n"))
w(v,'b_r3',rep(R,O,f"            const CallableInfo_{v}C& tInfo = pHeld->GetInfo();\n"))
K=f"struct CallableInfo_{v}C\n{{\n"
w(v,'b_k',rep(s,K,K+f"    CallableInfo_{v}C() {{}}\n"))
k=open(f'{W}{v}/b_k.cpp').read()
for n,x in enumerate(['nullptr','pChannel','(void*)(unsigned long long)nMethod','(void*)(((unsigned long long)nService << 32) | 0x80000000u | nMethod)','(void*)pVtbl','(void*)&tCallback']):
    w(v,f'c_{n}',rep(k,'nMethod, pTarget, new Handler',f'nMethod, {x}, new Handler'))
