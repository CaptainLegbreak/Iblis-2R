# match.py with extra dropped args from /root/s/extra.txt ("callee arg arg"), for trying only: nothing recorded (use --scratch)
import sys,json
sys.path.insert(0,'/home/claude/iblis-2r/tools'); sys.path.insert(1,'/home/claude/iblis-2r')
import ltcg,runpy
d=json.load(open(ltcg.TABLE))
for l in open('/root/s/extra.txt'):
    p=l.split('#')[0].split()
    if p:
        k='0x%016x'%int(p[0],16); k='0x'+k[2:].upper()
        e=d['callees'].setdefault(k,{'name':'','dropped':[]}); e['dropped']=sorted(set(e['dropped'])|{int(x) for x in p[1:]})
json.dump(d,open('/root/s/table_test.json','w')); ltcg.TABLE='/root/s/table_test.json'
assert '--scratch' in sys.argv
sys.argv[0]='/home/claude/iblis-2r/tools/match.py'
runpy.run_path(sys.argv[0],run_name='__main__')
