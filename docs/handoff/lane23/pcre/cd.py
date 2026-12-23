# cd.py name [ctx] [lines] [json modes]: compile the best form found by climb.py and diff it
import sys,json,subprocess; from clib import *; import specs
n=sys.argv[1]; c=sys.argv[2] if len(sys.argv)>2 else '0'; k=int(sys.argv[3]) if len(sys.argv)>3 else 50
M=json.loads(sys.argv[4]) if len(sys.argv)>4 else json.load(open('/root/pcre/climb.json')).get(n,[0,0,{}])[2]
t=G.gen(n,modes=M,**specs.base(n,M))[0]; print(n,M,score(n,t,'cd')); va='%X'%G.FN[n]; s='/tmp/cl/%s.cd'%va
f=[a for a,v in markers(s+'.cpp')[0].items() if v==G.FN[n]][0]
print('\n'.join(subprocess.run(['python3','/root/pcre/pd.py',s+'.obj',f,va,c],capture_output=True,text=True).stdout.splitlines()[:k]))
