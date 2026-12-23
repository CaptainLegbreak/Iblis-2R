import sys,subprocess,re,os
os.chdir('/home/claude/r2')
for l in open('/tmp/trial.txt'):
    v,c,r=l.split(' ',2)
    if 'EQUAL' in r or not int(sys.argv[1])<=int(c)<=int(sys.argv[2]): continue
    f=f'work/{v}/diff.txt'
    print(v,c,r.strip()[:80], os.listdir(f'work/{v}') if v=='1402388B0' else '')
