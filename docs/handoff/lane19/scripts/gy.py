# gy.py VA spec.py [n]: gx.py, then the best combination as /home/claude/new/VA.cpp (function name and address filled in), judged by many.py
import sys,subprocess,re,os
va,spec=sys.argv[1:3]
o=subprocess.run([sys.executable,'/home/claude/s/gx.py',va,spec,sys.argv[3] if len(sys.argv)>3 else '3'],capture_output=True,text=True,env=dict(os.environ,VA_=va)); o=o.stdout+o.stderr[-600:]
print('\n'.join(l[:500] for l in o.split('best source')[0].splitlines()))
if 'best source' in o:
    s=open('/tmp/gx_%s/best.cpp'%va).read(); s=re.sub(r'\bDo\(','sub_%016X('%int(va,16),s).replace('@VA@','0x%016X'%int(va,16))
    open('/home/claude/new/%s.cpp'%va,'w').write(s)
    subprocess.run([sys.executable,'/home/claude/s/strip.py','/home/claude/new/%s.cpp'%va])
    print('\n'.join(l[:200] for l in subprocess.run([sys.executable,'/home/claude/s/many.py','60',va],capture_output=True,text=True).stdout.splitlines()[:int(os.environ.get('L',60))]))
