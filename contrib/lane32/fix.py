"""Judge the kept source of a returned function (queue/attempted/VA/best.cpp; -c: work/VA/candidate.cpp) and apply the plain
marker and name fixes of tools/family.py. Run it in the repository's root, on functions that you have claimed."""
import sys,os,re
sys.path.insert(0,'tools')
import family as f
C=sys.argv[1]=='-c'
for a in sys.argv[1+C:]:
    va='0x%016X'%int(a,16)
    p=('work/%s/candidate.cpp' if C else 'queue/attempted/%s/best.cpp')%a
    t=open(p).read()
    st,t2,L=f.judge(va,t)
    if any(not 0x140000000<int(x,16)<0x142600000 for x in re.findall(r'//\s*0x0*(1[0-9A-Fa-f]{7,})\b',t2)): t2=t; open('work/%s/candidate.cpp'%a,'w').write(t)
    if st!='EQUAL' and st!='INCONSISTENT' and t2!=t: t2=t; open('work/%s/candidate.cpp'%a,'w').write(t); print('  (marker change dropped)')
    t3=t2
    for m in re.finditer(r'\b((?:sub|g)_0{7,8}(1[45][0-9A-F]{7}))\b[^\n]*//\s*0x0*(1[45][0-9A-F]{7})\s*$',t2,re.M):
        if m.group(2)!=m.group(3) and m.group(1).replace(m.group(2),m.group(3)) not in t3: t3=t3.replace(m.group(1),m.group(1).replace(m.group(2),m.group(3)))
    if t3!=t2: print('  renamed'); st,t2,L=f.judge(va,t3)
    # names that hold the old address
    print(a,st,'changed' if t2!=t else '')
    for l in L[:3]: print('    ',l[:420])
