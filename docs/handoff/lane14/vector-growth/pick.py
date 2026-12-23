import sys,os
v=sys.argv[1]; l=' '.join(sys.argv[2:]); g={}; exec(open('/home/claude/s/en_%s.py'%v).read(),g)
os.makedirs("/home/claude/iblis-2r/work/"+v,exist_ok=True); open('/home/claude/iblis-2r/work/%s/candidate.cpp'%v,'w').write(g['TEXTS'][g['LAB'].index(l)])
