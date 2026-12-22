# vec.py : compile one candidate and give it a score (0 equal, n bytes different, 1000+ when the length is off)
import subprocess,re,os
def job(a):
    va,n,s=a; f=f'/tmp/vars/{va}/{n}.cpp'; open(f,'w').write(s)
    o=subprocess.run(['python3','tools/match.py','0x'+va,'--scratch','--src',f],capture_output=True,text=True).stdout.splitlines()
    o=[l for l in o if 'scratch' not in l]; t=o[1] if len(o)>1 else ''
    m=re.search(r'(\d+) byte\(s\) differ',t); 
    k=0 if o and o[0].startswith(('EQUAL','INCONS')) else int(m[1]) if m else 5000
    if k>=1000:
        r=subprocess.run(['python3','-I',os.path.dirname(os.path.abspath(__file__))+'/dd.py',va],capture_output=True,text=True,env=dict(os.environ,DDP=f[:-4])).stdout
        m=re.search(r'ratio ([\d.]+)',r)
        if m: k=1000+round(1000*(1-float(m[1])),1)
    return (k,n,o[0] if o else '?',t[:150])
