import json,sys,run,os
L=json.load(open('/tmp/clist.json'))
if len(sys.argv)>2: L=[x for x in L if x[0] in sys.argv[2:]]
os.environ['WD']='1'; os.environ['WC']='/home/claude/s/rfd/w/cc'
r=run.run([(x[0],x[1],T) for x in L for T in (101,100,40)],6,3,'cc')
json.dump(r,open(sys.argv[1],'w'))
b={}
for y in r:
    if y.get('ratio',-1)>=b.get(y['r'],{}).get('ratio',-1): b[y['r']]=y
for y in sorted(b.values(),key=lambda y:y.get('ratio',-1)): print(y['r'],y['d'],y['T'],y.get('size'),y.get('osize'),y.get('ratio'),y.get('err','')[:150],y.get('fail'))
