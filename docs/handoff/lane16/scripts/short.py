import sys,json; sys.path.insert(0,'/root/scripts'); import scanmem as M,re
va,lo=sys.argv[1],int(sys.argv[2],16)
F={f[0][-9:]:f[1] for f in json.load(open('build/functions.json'))['functions']}
b=int(va,16); o=M.off(lo-0x140000000); out=[(i.address,i.size,i.mnemonic+' '+i.op_str) for i in M.md.disasm(M.data[o:o+F[va]-(lo-b)],lo)]
if len(sys.argv)>3: out=[x for x in out if x[0]<int(sys.argv[3],16)]
def cs(t):
    q=M.off(t-0x140000000)
    if not q: return ''
    s=M.data[q:q+70].split(b'\0')[0]; return repr(s.decode('latin1')) if len(s)>1 and all(32<=c<127 for c in s) else ''
i=0
while i<len(out):
    a,n,x=out[i]
    m=re.match(r'test (r\w+), \1$',x)
    if m:
        j=i
        while j<len(out) and j-i<20 and '0x1407e3030' not in out[j][2]: j+=1
        if j<len(out) and j-i<20 and any('lock xadd' in q[2] for q in out[i:j]): print('%X release %s'%(a,m[1])); i=j+1; continue
    m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',x)
    if m:
        t=a+n+int(m[2],16)*(1 if m[1]=='+' else -1); x=re.sub(r'\[rip.*?\]','{%X %s}'%(t,cs(t)),x)
    print('%X %s'%(a,x)); i+=1
