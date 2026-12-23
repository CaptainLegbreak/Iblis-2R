"""fixn.py FILE.cpp...: rename members the way match.py asks (verified tree names), until it stops asking. File name = VA."""
import sys,re,subprocess,os
for f in sys.argv[1:]:
    va=os.path.basename(f)[:-4]
    for k in range(8):
        o=subprocess.run(['bash','/home/user/s/m.sh',va,f,'60'],capture_output=True,text=True).stdout
        L=re.findall(r'(\w+)\+0x\w+ is (\w+) in the verified tree \([^)]*\), not (\w+): use that name',o)
        if not L: break
        s=open(f).read()
        for st,a,b in L:
            m=re.search(r'struct %s\n\{.*?\n\};'%st,s,re.S)
            s=re.sub(r'(->|\.)%s\b'%b,r'\1'+a,s)
            if m: s=s.replace(m[0],re.sub(r'\b%s\b'%b,a,m[0]),1)
        open(f,'w').write(s)
    print(va,k,o.strip()[:700])
