# names.py VA file : renames functions/data/fields as match.py's consistency messages ask (in place); prints what is left
import sys,re,subprocess
v,f=sys.argv[1:3]; R='/home/claude/iblis-2r/'; p=R+f'work/{v}/{f}.cpp'
for _ in range(4):
    o=subprocess.run(['python3','/mnt/project-files/d2r/lane13/stackroom/room_wide.py','0x'+v,'--scratch','--src',p],capture_output=True,text=True,cwd=R).stdout
    s=open(p).read(); L=s.split('\n'); ch=0
    for m in re.finditer(r':(\d+): 0x(\w+) is (\S+) in the verified tree; declare it under that name',o):
        l=L[int(m[1])-1]; n=re.search(r'(\w+)\s*(?:\(|\[|;|=)',l)
        if n: s,k=re.subn(r'\b%s\b'%n[1],m[3].split('::')[-1],s); ch+=k; print('ren',n[1],m[3])
    for m in re.finditer(r'(\w+)\+0x\w+ is (\w+) in the verified tree \(\S+\), not (\w+): use that name',o):
        s,k=re.subn(r'\b%s\b'%m[3],m[2],s); ch+=k; print('field',m[3],m[2])
    if not ch: break
    open(p,'w').write(s)
print('\n'.join(x[:420] for x in o.split('\n')[1:12]))
