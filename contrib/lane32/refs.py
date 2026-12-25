# refs.py VA len : the strings (one byte before the shown start is what str.py skips) that the function points at
import sys,re,subprocess
sys.argv,va,n=[sys.argv[0]],sys.argv[1],sys.argv[2]
L=[l.split(None,1) for l in subprocess.run(['python3','/root/s/imgdis.py',va,n],capture_output=True,text=True).stdout.split('\n') if l.strip()]
for i,(a,t) in enumerate(L[:-1]):
    m=re.search(r'\[rip \+ (0x\w+)\]',t)
    if m:
        ad=int(L[i+1][0],16)+int(m[1],16)
        r=subprocess.run(['python3','/root/s/str.py','%X'%ad],capture_output=True,text=True).stdout
        if 'lea' in t or r: print(a,t.strip(),'%X'%ad,r[9:90].strip())
