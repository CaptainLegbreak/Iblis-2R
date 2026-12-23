"""kbuild.py VA CALLEE... : the best attempt with those solved callees in the unit (contrib/callees.py build) as work/VA/k.cpp, and its diff"""
import sys,os,subprocess; os.chdir('/home/claude/iblis-2r'); a=sys.argv[1:]; sys.argv=['x','140000000']; sys.path.insert(0,'contrib'); import callees as C
v=a[0]; s=open(f'queue/attempted/{v}/best.cpp').read(); t,u=C.build(s,a[1:]); os.makedirs('work/'+v,exist_ok=True); open(f'work/{v}/k.cpp','w').write(t); print(u)
print(subprocess.run(['python3','/home/claude/scripts/mt.py','diff',v,'k.cpp','3'],capture_output=True,text=True).stdout[-2500:])
