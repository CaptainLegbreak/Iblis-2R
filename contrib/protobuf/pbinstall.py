"""pt/ + sym.json + the image's vtables -> Source/Proto/*.pb.h (addresses marked), *.pb.cc, *.ltcg.h; ov/ -> Source/Include"""
import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import sys,os,re,json,shutil,struct,collections
sys.path.insert(0,H)
from pbcmp import *
B=W+'/';D=R+'/'
S=json.load(open(B+'sym.json'))
mem=collections.defaultdict(dict)   # 'ns::X' -> {(name, param): va}
for k,v in S.items():
    k0=k.split('|')[-1]
    m=re.match(r'\?(\?0|\?1|\w+)@?((?:\w+@)+)@(.*)$',k0)
    if not m or k0.startswith(('??_','??$')) or '|' in k: continue
    n,sc,rest=m.groups();sc=sc.split('@')[:-1][::-1];c='::'.join(sc)
    n={'?0':sc[-1],'?1':'~'+sc[-1]}.get(n,n)
    p=''
    if n in('MergeFrom','CopyFrom') or n==sc[-1]:
        q=re.search(r'AEB[UV](\d|\w+@)',rest);p='' if not q else ('Message' if q.group(1)=='Message@' else 'self')
    mem[c][(n,p)]=v
bycls={m['cls']:m for m in M.values()}
SL=['~','GetTypeName','New','Clear','IsInitialized','InitializationErrorString','CheckTypeAndMergeFrom','MergePartialFromCodedStream','ByteSize','SerializeWithCachedSizes','SerializeWithCachedSizesToArray','GetCachedSize',('CopyFrom','Message'),('MergeFrom','Message'),'DiscardUnknownFields','SpaceUsed','SetCachedSize','GetReflection','GetMetadata']
for c,m in bycls.items():
    if m.get('lite') and m['file'] and not os.path.exists(B+'pt/'+m['file'][:-6]+'.pb.h'): continue
    if not m.get('vtable'): continue
    vt=int(m['vtable'],16)
    for i,n in enumerate(SL):
        if i in(0,): continue
        a=unrebase(struct.unpack('<Q',IMG.read(vt+8*i-0x140000000,8))[0])
        key=n if isinstance(n,tuple) else (n,'')
        old=mem[c].get(key)
        if old and int(old,16)!=a: print('vtable disagrees',c,key,old,hex(a))
        mem[c][key]='0x%016X'%a
    if m.get('default_instance'): mem[c][('default_instance_','')]='0x%016X'%int(m['default_instance'],16)
def mark(text):
    out=[];ns=[];cls=None;buf='';guard=False
    for l in text.split('\n'):
        m=re.match(r'^namespace (\w+) \{$',l)
        if m: ns.append(m.group(1))
        elif re.match(r'^\}\s+// namespace (\w+)$',l) and ns: ns.pop()
        m=re.match(r'^class (\w+) : public ',l)
        if m: cls='::'.join(ns+[m.group(1)])
        if l=='};': cls=None
        s=l.strip();a=None
        if cls and l.startswith('  ') and s.endswith(';') and '//' not in l and not s.startswith(('friend','return','inline')):
            x=re.sub(r'\s+',' ',(buf+' '+s) if s.startswith('::google::protobuf::io') else s)
            q=re.search(r'(~?\w+)\((.*)\)[^()]*;$',x) if '(' in x else re.search(r'^static \w+\* (default_instance_);$',x)
            if q:
                n=q.group(1);pr=q.group(2) if q.lastindex>1 else ''
                p=''
                if n in('MergeFrom','CopyFrom') or n==cls.split('::')[-1]: p='' if not pr else 'Message' if 'protobuf::Message' in pr else 'self'
                a=mem.get(cls,{}).get((n,p))
        elif not cls and s.startswith('void ') and s.endswith('();') and 'protobuf_' in s:
            n=re.search(r'(protobuf_\w+)\(',s).group(1);a=mem.get('::'.join(ns),{}).get((n,''))
        elif cls and s=='int GetCachedSize() const { return _cached_size_; }': a=mem[cls].get(('GetCachedSize',''))
        elif cls and s.startswith('inline ') and s.endswith(';') and 'mutable_' in s:
            n=re.search(r'(mutable_\w+)\(',s);a=n and mem.get(cls,{}).get((n.group(1),''))
        q=re.match(r'^inline (.*?)(\w+)::(mutable_\w+)\((.*\) \{)$',l)
        if q and (q.group(3),'') in mem.get('::'.join(ns+[q.group(2)]),{}): out.append('#ifdef IBLIS_OUT_OF_LINE   // retail keeps this accessor at '+mem['::'.join(ns+[q.group(2)])][(q.group(3),'')]);guard=True   # its callers call it
        buf=s
        out.append(l+('   // '+a if a else ''))
        if guard and l=='}': out.append('#endif');guard=False
    return '\n'.join(out)
if __name__=='__main__':
    for d,_,fs in os.walk(B+'pt'):
        for f in fs:
            p=os.path.join(d,f);q=D+'Source/Proto/'+os.path.relpath(p,B+'pt');s=open(p).read()
            open(q,'w').write(mark(s) if f.endswith('.pb.h') else s)
    for d,_,fs in os.walk(B+'ov'):
        for f in fs:
            p=os.path.join(d,f);q=D+'Source/Include/'+os.path.relpath(p,B+'ov')
            os.makedirs(os.path.dirname(q),exist_ok=True)
            if 'entt' in p or 'FreeType' in p or f=='Structs.h': continue
            shutil.copy(p,q)
    json.dump({'%s::%s%s'%(c,n,'#'+p if p else ''):v for c,d in mem.items() for (n,p),v in d.items()},open(B+'mem.json','w'),indent=0)
