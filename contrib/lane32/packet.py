# packet.py VA.. : small inlined callees of 91923 and moved offsets
import re,sys
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v; s=open(p).read(); o=s; ch=[]
    # 0x140255AD0(list, fn): the store of the remove callback at +0x80 is inlined
    m=re.search(r"void (\w+)\((\w+\*) \w+, ([^;\n]*)\);[^\n]*0x0*140255AD0\n(// iblis[^\n]*\n)?",s)
    if m:
        s=s.replace(m[0],"// Notes what to call when the list's state ends.\ntemplate <class T> static __forceinline void SetRemove_140255AD0(%s pList, T* pfnRemove) { *reinterpret_cast<T**>(reinterpret_cast<char*>(pList) + 0x80) = pfnRemove; }\n"%m[2])
        s=re.sub(r"\b%s\("%m[1],"SetRemove_140255AD0(",s); ch.append('remove')
    # data tables: everything behind 0x260 is 0x38 lower
    def tab(m):
        t=m[0]
        if not re.search(r"0x(1[012][0-9A-F]{2}|2[6-9A-F][0-9A-F]|[3-9A-F][0-9A-F]{2})\b",t): return t
        def f(x):
            n=int(x[1],16); return '0x%X'%(n-0x38) if 0x260<=n<0x1400 else x[0]
        return re.sub(r"0x0*([0-9A-Fa-f]+)\b",f,t)
    n=re.sub(r"struct (?:D2DataTablesStrc|DataTables\w*|D2DataTables)\n\{.*?\n\};",tab,s,flags=re.S)
    if n!=s and '--tables' in sys.argv: s=n; ch.append('tables')
    elif n!=s:
        # only when the unit was not touched yet: 0x2D0 (states) or 0x1160 (missiles) or 0x1298 (item stats) or 0x11E8 (skills) in it are 95032's
        if re.search(r"0x(2D0|1160|1158|1298|1290|11E8|11F0|1370|268|260|1128)\b",s) and not re.search(r"0x(298|1260|11B0|230|228|1350)\]",s): s=n; ch.append('tables')
    s2=re.sub(r"\b0xB30\b","0xAF0",s)
    if s2!=s: s=s2; ch.append('states')
    if s!=o: open(p,'w').write(s); print(v,*ch)
