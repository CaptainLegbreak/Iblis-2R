"""refused.py [file...|--mine]: list refused source forms"""
import re,sys,subprocess,os,glob,json
def strip(s): 
    s=re.sub(r'/\*.*?\*/','',s,flags=re.S); return re.sub(r'//[^\n]*','',s)
PAT=[('barrier',r'_ReadWriteBarrier|_ReadBarrier|_WriteBarrier|_mm_[lms]fence'),('volatile',r'\bvolatile\b'),('restrict',r'__restrict'),('asm',r'__asm|\bnaked\b'),('pragma',r'#\s*pragma\s+(optimize|code_seg|section)'),('opts',r'opt:s')]
def check(src):
    t=strip(src); return [n for n,p in PAT if re.search(p,t if n!='opts' else src)]
if __name__=='__main__':
    if sys.argv[1]=='--mine':
        fs=[]
        for v in json.load(open('/home/claude/s/rfd/done.json')):
            for d in glob.glob('/home/claude/iblis-2r/queue/*/%s/candidate.cpp'%v): fs.append(d)
    else: fs=sys.argv[1:]
    n=0
    for f in fs:
        n+=1; r=check(open(f,errors='replace').read())
        if r: print(f.split('/')[-2],f.split('/')[-3],r)
    print(n,'checked')
