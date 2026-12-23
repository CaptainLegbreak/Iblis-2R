# mda.py CALLEE:ARG,... -- match.py args : match.py with extra dropped-argument entries, for trying only (--scratch); the repo's table stays as it is
import sys,runpy,json,os,re
sys.path.insert(0,'/home/claude/iblis-2r/tools'); sys.path.insert(1,'/home/claude/iblis-2r')
E=sys.argv[1]; sys.argv=[sys.argv[0]]+sys.argv[2:]; assert '--scratch' in sys.argv
import ltcg
d=json.load(open(ltcg.TABLE)); c=d['callees']
for x in E.split(','):
    k,a=x.split(':'); k='0x%016X'%int(k,16); e=c.setdefault(k,{'name':'sub_'+k[2:],'dropped':[],'sites':1,'manual':True,'evidence':'trial'}); e['dropped']=sorted(set(e['dropped'])|{int(a)})
p='/tmp/mda_%d.json'%os.getpid(); json.dump(d,open(p,'w')); ltcg.TABLE=p
sys.argv[0]='/home/claude/iblis-2r/tools/match.py'
try: runpy.run_path(sys.argv[0],run_name='__main__')
finally: os.remove(p)
