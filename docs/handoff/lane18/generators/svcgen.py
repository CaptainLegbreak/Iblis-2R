import sys,struct,re
sys.argv=['x']
exec(open('/home/claude/gen/svc.py').read().split("if __name__=='__main__'")[0]+"\n") if False else None
import importlib.util
spec=importlib.util.spec_from_file_location('svc','/home/claude/gen/svc.py'); svc=importlib.util.module_from_spec(spec); spec.loader.exec_module(svc)
d=open('/home/claude/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; nsec=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(nsec):
    o=pe+24+opt+40*i; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); secs.append((va,vs,rp))
def st(v):
    r=int(v,16)-0x140000000
    for va,vs,rp in secs:
        if va<=r<va+vs: b=d[rp+r-va:rp+r-va+200]; return b[:b.index(0)].decode()
M=open('/home/claude/iblis-2r/queue/matched/141271850/candidate.cpp').read()
for v in '1412B12A0 1412C13B0 1412AD3D0 1412B7240 1412C0FA0 1412B5780 1412B24A0'.split():
    name,n,h,meth,L=svc.gen(v,{})
    N=st(name); assert len(N)==n,(v,N,n)
    t=M.replace('bgs.protocol.connection.v1.ConnectionService',N).replace('00000001417EA7D0[45]',f'0000000{name}[{n+1}]').replace('00000001417EA7D0','0000000'+name).replace('141271850',v)
    i=t.index(f'    Service_{v} tService(0x'); 
    b=f'    Service_{v} tService(0x{h:08X}, g_0000000{name});\n    tService.tMethods.Reserve({len(meth)});\n'
    for ln,s,idn,op,key in meth:
        S=st(s); assert len(S)==ln,(v,S,ln)
        b+=f'    tService.tMethods.Set({int(key,0) if key else "KEY"}, Value_141271720("{S}", {ln}, 0x{idn:016X}ull, {int(op,0) if op else "OPT"}));\n'
    last=[x for x in L if re.match(r'call q\[rax( \+ 8)?\]',x)][-1]
    b+=f'    g_0000000141EBC5B8.pSink->{"AddListener" if last=="call q[rax]" else "AddService"}(nChannel, 0x{h:08X}, tService);\n}}\n'
    svc.w(v,'a0',t[:i]+b); print(v,len(meth),last,b.count('KEY')+b.count('OPT'))
