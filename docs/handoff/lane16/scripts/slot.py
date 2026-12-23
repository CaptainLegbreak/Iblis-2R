# slot.py VA gen.py REGEX : prints, per variant, the listing lines of our object that match
import sys,re,importlib.util,subprocess,os
va,g,rx=sys.argv[1:4]
sp=importlib.util.spec_from_file_location('g',g); m=importlib.util.module_from_spec(sp); sp.loader.exec_module(m)
for l,t in m.gen():
    open('/tmp/slot.cpp','w').write(t)
    r=subprocess.run(['bash','/tmp/chk.sh',va,'/tmp/slot.cpp'],capture_output=True,text=True).stdout.split('\n')
    o=subprocess.run(['python3','/root/scripts/sd.py',va],capture_output=True,text=True).stdout
    h=[x[52:].strip() for x in o.split('\n') if len(x)>52 and re.search(rx,x[52:])]
    print(l,(r[1] if len(r)>1 else '')[:5],h[:6])
