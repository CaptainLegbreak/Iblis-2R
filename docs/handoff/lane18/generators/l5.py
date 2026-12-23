from atom import *
import itertools
v='140C0E780'
NA="// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n__declspec(noalias) "
for b in('b00KBALCG','b00KABLCG'):
    s=open(f'{W}{v}/c{b}.cpp').read()
    A=NA+"bool sub_0000000140C44300("; B=NA+"bool sub_0000000140C4AEA0("; C="    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n    __declspec(noalias) Optional_140C516A0 sub"
    C=C.replace("\n    __decl","\n__decl"); assert A in s and B in s and C in s
    for m in itertools.product((0,1),repeat=3):
        t=s
        if m[0]: t=t.replace(A,A[len(NA):])
        if m[1]: t=t.replace(B,B[len(NA):])
        if m[2]: t=t.replace(C,"    Optional_140C516A0 sub")
        w(v,f'h{b}{"".join(map(str,m))}',t)
        w(v,f'i{b}{"".join(map(str,m))}',t.replace("        long long nIndex;\n        if (Find(nId, &nIndex, pGuard))","        long long nIndex;\n        const bool bFound = Find(nId, &nIndex, pGuard);\n        if (bFound)"))
