"""ours.py VA file REGEX [n]: our disassembly n lines around the first line that matches"""
import subprocess,sys,re
va,f,rx=sys.argv[1:4]; n=int(sys.argv[4]) if len(sys.argv)>4 else 12
o=subprocess.run(['python3','/home/user/s/dd.py',va,f,'400'],capture_output=True,text=True).stdout.split('\n')
L=[l[3:54].rstrip() if len(l)>3 else l for l in o]; L=[l for l in L if l]
for i,l in enumerate(L):
    if re.search(rx,l): print('\n'.join(L[max(0,i-n):i+n])); break
