import sys,re,os
src=open('/home/claude/s/hoist.py').read()
exec(src.split("import json\npat=")[0])
import bisect
part=src.split("# function starts")[1].split("for h,t in hits:")[0]; exec("import bisect\n"+part.replace("import bisect",""))
pat=b'\xc5\x90\xc6\x6a'; i=0; from collections import Counter,defaultdict; C=Counter(); L=defaultdict(list)
W32=lambda r:{'rax':'eax','rcx':'ecx','rdx':'edx','rbx':'ebx','rsi':'esi','rdi':'edi','rbp':'ebp'}.get(r, r+'d' if r[1:].isdigit() else r)
while True:
    i=d.find(pat,i+1)
    if i<0: break
    s=None
    for back in (3,2):
        x=next(md.disasm(d[i-back:i+4],0),None)
        if x and x.mnemonic=='imul' and x.size==back+4: s=x; break
    if not s: continue
    prod=s.op_str.split(',')[0]
    for y in md.disasm(d[i+4:i+44],0):
        if y.mnemonic=='add' and prod in y.op_str.split(', '):
            a,b_=y.op_str.split(', '); k='prod' if a==prod else 'high'; break
        if y.mnemonic=='lea' and prod in y.op_str and '+' in y.op_str:
            k='lea '+('prod+' if ('['+prod) in y.op_str else '+prod'); break
        if y.mnemonic[0]=='j' or y.mnemonic=='call': k='?'; break
    else: k='?'
    h=rva(i); j=bisect.bisect(st,h)-1; a=root(j)
    for _ in range(3): a=root(bisect.bisect(st,a)-1)
    v='%X'%(0x140000000+a); m=v in M
    C[(k,m)]+=1; L[(k,m)].append((v,'%X'%h))
print(C)
for k in ('high','lea prod+','lea +prod'): print(k,'MATCHED',L[(k,True)][:60])
print('OPEN',L[('high',False)]); print(L[('lea prod+',False)])
