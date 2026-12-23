# writes a draft from the image: python3 contrib/classreg/lib/make.py 140F88E00 -> work/140F88E00/cur.cpp and its distance
import sys; v=sys.argv[1]; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from full3 import *
import os; os.makedirs('work/'+v,exist_ok=True)
import io,contextlib
f=io.StringIO()
with contextlib.redirect_stdout(f): b=builder(int(v,16)); b.al=0; L=[x for x in vs(b,((),('-e',))) if 'cur' in x[0]][:1]
for n,t in L:
    open('work/%s/cur.cpp'%v,'w').write(t)
    try: c=mass.code(int(v,16),[t])[0]; print(n,'ok',mass.diff(mass.orig(int(v,16)),c))
    except SystemExit as e: print(n,'\n'.join([l for l in str(e).split('\n') if 'error' in l][:5]))
