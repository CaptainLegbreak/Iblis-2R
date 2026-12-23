import sys; sys.path.insert(0,'/root'); from sd import *
def ours(v,path=None):
    path=path or '/home/claude/iblis-2r/work/%s'%v
    src=open(path+'/candidate.cpp').read(); o=Obj(path+'/candidate.obj')
    m=re.search(r'^// 0x0*%s\b[^\n]*\n(?://[^\n]*\n|template[^\n]*\n|static |__declspec\([^\n]*\n)*([^\n]*\n?[^\n]*)\('%v,src,re.M|re.I)
    line=m.group(1) if m else ''
    ids=re.findall(r'([A-Za-z_]\w*::)?(~?\w+)\s*(?:<[^>]*>)?$',line.split('(')[0].strip())
    nm=ids[-1][1] if ids else v; cl=ids[-1][0].rstrip(':') if ids else ''
    fs=o.functions(); pick=[]
    for s in fs:
        n=s['name']
        if nm.startswith('~'): ok=n.startswith('??1'+cl)
        elif nm==cl and cl: ok=n.startswith('??0'+cl)
        elif nm=='operator': ok='@'+cl in n and n.startswith('??')
        else: ok=n.startswith('?'+nm+'@'+(cl+'@' if cl else '')) or n==nm
        if ok: pick.append(s)
    if not pick: pick=[s for s in fs if v in s['name']] or fs
    size=w.functions()[va_key('0x'+v)]['size']
    def ext(s):
        sec=o.sections[s['sec']-1]; return sec['data'][s['value']:]
    s=min(pick,key=lambda s:abs(len(ext(s))-size))
    b=ext(s); rel={}
    for off,sy,t in o.sections[s['sec']-1]['relocs']: rel[off-s['value']]=o.symbols[sy]['name']
    out=[]
    for i in md.disasm(b,0):
        op=i.op_str
        if i.mnemonic[0]=='j' and op.startswith('0x'): op='+'+op.replace('0x','')
        r=[n for k,n in rel.items() if i.address<=k<i.address+i.size]
        if r:
            if i.mnemonic in('call','jmp') and '[' not in op: op='0x140000000 {%s}'%r[0][:46]
            elif 'rip' in op: op=op.replace('rip]','rip + 0x0]')+' {%s}'%r[0][:30]
        out.append((i.address,i.mnemonic+' '+op))
    return s['name'],len(b),out
if __name__=='__main__':
    for v in sys.argv[1:]:
        n,l,A=ours(v); B=dis('0x'+v)
        print('==',n,'ours',l,'orig',w.functions()[va_key('0x'+v)]['size'],'   (left ours | right original)')
        show(A,B)
