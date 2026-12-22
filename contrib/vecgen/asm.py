# asm.py VA... : compact listing, several instructions a line, a new line at each jump target
import subprocess,sys,re,os
for v in sys.argv[1:]:
    t=subprocess.run([sys.executable,'-I',os.path.dirname(os.path.abspath(__file__))+'/imgdiff.py',v],capture_output=True,text=True).stdout.splitlines()
    ins=[]
    base=int(v,16)
    for l in t:
        m=re.match(r'\s*([0-9a-f]+) (.*)',l)
        if m: ins.append((int(m.group(1),16),m.group(2)))
    tg=set()
    for o,s in ins:
        m=re.match(r'j\w+ 0x([0-9a-f]+)',s)
        if m: tg.add(int(m.group(1),16)-base)
    print('=== '+v,len(ins)); out=''
    for o,s in ins:
        s=s.replace('qword ptr ','').replace('dword ptr ','d').replace('byte ptr ','b').replace('xmmword ptr ','x').replace('word ptr ','w')
        s=re.sub(r'^(j\w+) 0x([0-9a-f]+)',lambda m:'%s L%x'%(m.group(1),int(m.group(2),16)-base),s)
        s=re.sub(r'^call 0x','call ',s); s=re.sub(r'\[rip [^\]]*\]\s*;',r'@',s)
        if o in tg: print(out); out='L%x: '%o
        out+=s.strip()+'; '
    print(out)
