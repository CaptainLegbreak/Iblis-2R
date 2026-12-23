# chk.py VA file: compares every function of the source that has a body and an address of its own with the image
import sys; v,f=sys.argv[1:3]; sys.argv=['x']; import mass,re,os
s=open(mass.R+'/work/%s/%s.cpp'%(v,f)).read(); i=s.index('\nClassInfo* sub_'); show=1
A=[]
for m in re.finditer(r'// 0x(\w{16})\n(?:static |inline )?(?:__declspec\(noinline\) )?([\w*& ]+?)\s(\w+|operator\S+)\(([^)]*)\)\n\{',s): A.append((int(m.group(1),16),m.group(3),m.group(4)))
F={}
for nm,c in mass.objs(s): F[nm]=mass.norm(c)
for va,n,ar in A:
    if va not in mass.SZ: print('%X %s not a function'%(va,n)); continue
    O=mass.orig(va); C=[(mass.diff(O,c),k,c) for k,c in F.items() if (k.startswith('?%s@'%n) or n.startswith('operator') and k.startswith({'operator<<':'??6','operator>>':'??5','operator->*':'??J'}[n]))]
    C.sort(key=lambda x:x[0]); print('%X %-24s'%(va,n),len(O),[(x[0],x[1][:60]) for x in C[:3]])
    if C and C[0][0] and C[0][0]<40: print(mass.sdiff(O,C[0][2]))
