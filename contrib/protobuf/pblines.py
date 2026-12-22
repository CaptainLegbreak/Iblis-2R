import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import json,os,re,sys,collections
G=W+'/'+(sys.argv[1] if len(sys.argv)>1 else 'gen')
os.chdir(R+'/')
P=json.load(open('build/proto_names.json'));F=P['functions'];M=P['messages']
src={}
for r,_,fs in os.walk(G):
  for f in fs:
    if f.endswith('.pb.cc'): p=os.path.join(r,f);src[os.path.relpath(p,G)[:-6]]=open(p).read().split('\n')
c=collections.Counter();delta=collections.defaultdict(list)
for va,e in F.items():
  if not e.get('name','').endswith('::MergeFrom'): continue
  p='queue/matched/%X/candidate.cpp'%int(va,16)
  if not os.path.exists(p): continue
  m=re.search(r'^#line (\d+) "([^"]*)"',open(p).read(),re.M)
  if not m: c['noline']+=1;continue
  m0=M[e['message']];f=m0['file'][:-6];L=src.get(f)
  if not L: c['nofile']+=1;delta['nofile '+f].append(0);continue
  # find in class
  short=e['name'].split('::')[-2]
  cl=short
  want=[i+1 for i,l in enumerate(L) if re.match(r'void (\w+)::MergeFrom\(const ::google::protobuf::Message& from\)',l) and re.match(r'void (\w+)::',l).group(1)==cl]
  if not want: c['noclass']+=1;continue
  d=int(m.group(1))-(want[0]+1);delta[f].append(d);c['ok' if d==0 else 'off']+=1
json.dump({f:d[0] for f,d in delta.items() if len(set(d))==1 and not f.startswith("nofile")},open(W+'/pad.json',"w"))
print(c);print(*[(f,sorted(set(d))) for f,d in sorted(delta.items()) if set(d)!={0}][:40],sep='\n')
