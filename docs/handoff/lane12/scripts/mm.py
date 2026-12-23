# mm.py VA files...: score with match.py's own comparison (dropped arguments applied)
import sys,os,json; C=os.getcwd(); A=sys.argv[:]
sys.path[:0]=['/home/claude/iblis-2r/contrib/permute','/home/claude/iblis-2r/contrib','/home/claude/iblis-2r/tools']
os.environ.pop('TMPDIR',None); os.chdir('/home/claude/iblis-2r')
import automut,steps
os.makedirs(automut.TMP,exist_ok=True)
va=automut.va_key('0x'+A[1]); its=[(os.path.basename(f),open(os.path.join(C,f)).read()) for f in A[2:]]
for r in sorted(steps.ev(va,its),key=lambda r:r[0]): print(r[0],r[1],r[3][:110])
