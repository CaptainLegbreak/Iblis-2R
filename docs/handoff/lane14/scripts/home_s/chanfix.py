import re,subprocess,sys
for v in sys.argv[1:]:
    p=f'/home/claude/iblis-2r/work/{v}/candidate.cpp';t=open(p).read()
    t=re.sub(r'(f_20;  +// 0x20)',r'\1 (0x20 to 0x34: a repeated field)',t,0) if 0 else t
    m=re.search(r'    (sub_0000000141\w+)\((pClient->pServices[^,]*),([^;]*)&tRequest([^;]*)tJob([^;]*)\);',t)
    f=m[1]; d=re.search(r'void %s\([^;]*\);'%f,t)[0]; im=re.search(r'IMessage_141\w+(?= const\*)',d)
    im=im[0] if im else None
    if not im: print(v,d); continue
    t=t.replace(m[0],f"    {f}({m[2]}, reinterpret_cast<const {im}*>(&tRequest), reinterpret_cast<const Payload_1413832F0&>(tJob));")
    open(p,'w').write(t); print(subprocess.run(['tidy',v],capture_output=True,text=True).stdout[:700])
