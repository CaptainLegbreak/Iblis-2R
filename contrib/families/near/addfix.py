# addfix.py VA in out : after nport.py of a protobuf AddDesc function: file path, first line, descriptor size and .proto name read from the image
import os,sys,re,subprocess
v,a,b=sys.argv[1:4]; s=open(f'work/{v}/{a}.cpp').read(); r=lambda x:subprocess.run(['python3',os.path.join(os.path.dirname(os.path.abspath(__file__)),x),v],capture_output=True,text=True).stdout
L=[l.split(' ',2)[2] for l in r('strs.py').split('\n') if l and 'CHECK' not in l]; pb=[x for x in L if x.endswith('.pb.cc')][0]; pr=[x for x in L if x.endswith('.proto')][0]
D=r('show.py'); ln=int(re.search(r'mov (?:r9d|r8d|edx|d\[r\w+ [+-] 0x[0-9a-f]+\]), (0x[0-9a-f]+)\n(?:.*\n){0,14}?.*call 0x1415dc818',D)[1],16) if 0 else None
k=re.search(r'#line (\d+) "([^"]*)"',s); s=s.replace(k[2],pb.replace('\\','\\\\'))
s=re.sub(r'InternalRegisterGeneratedFile\("[^"]*"','InternalRegisterGeneratedFile("%s"'%pr,s)
z=re.search(r'mov edx, (0x[0-9a-f]+)[^\n]*\n(?:[^\n]*\n)?[^\n]*call 0x140a808c0',D); 
if z: s=re.sub(r'(sub_0000000140A808C0\(g_\w+, )\d+',lambda m:m[1]+str(int(z[1],16)),s)
c=re.findall(r'mov d\[rbp - 0x40\], (0x[0-9a-f]+)',D); 
if c: s=s.replace(k[0].split('"')[0],'#line %d '%int(c[0],16)); l2=re.findall(r'^#line (\d+)$',s,re.M); s=re.sub(r'^#line \d+$','#line %d'%int(c[1],16),s,flags=re.M) if len(c)>1 else s
open(f'work/{v}/{b}.cpp','w').write(s); print(v,z and int(z[1],16),c)
