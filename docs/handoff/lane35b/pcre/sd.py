# sd.py name src ctx lines : diff of a source file against the image
import sys,subprocess; from clib import *
n,src=sys.argv[1:3]; t=open(src).read(); print(score(n,t,'sd')); va='%X'%G.FN[n]; s='/tmp/cl/%s.sd'%va
f=[a for a,v in markers(s+'.cpp')[0].items() if v==G.FN[n]][0]
print('\n'.join(subprocess.run(['python3','/root/pcre/pd.py',s+'.obj',f,va,sys.argv[3]],capture_output=True,text=True).stdout.splitlines()[:int(sys.argv[4])]))
