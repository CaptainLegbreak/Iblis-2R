# tablediff.py COMMIT : what a commit changes in build/ltcg_dropped_args.json, against my approved list
import json,subprocess,sys
c=sys.argv[1]; g=lambda r:{k:(set(v['dropped']),{a:b for a,b in v.items() if a!='dropped'}) for k,v in json.loads(subprocess.run(['git','-C','/tmp/boardrepo','show',r+':build/ltcg_dropped_args.json'],capture_output=True).stdout)['callees'].items()}
a,b=g(c+'~1'),g(c); A=json.load(open('/home/claude/approved_args.json')); new=[(k[-9:],i) for k in b for i in b[k][0]-a.get(k,(set(),))[0]]
print('added',len(new),new[:8],'| not approved',[x for x in new if x[1] not in A.get('0x0000000'+x[0],[])],'| removed',[k for k in a if k not in b or a[k][0]-b[k][0]],'| altered',[k for k in a if k in b and a[k][1]!=b[k][1]])
print('files:',subprocess.run(['git','-C','/tmp/boardrepo','show','--name-only','--format=',c],capture_output=True,text=True).stdout.split())
