"""compare every known function of a compiled .pb.obj against the image, relocations masked; harvest targets"""
import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import sys,json,re,struct,os
sys.path.insert(0,R+'/tools')
from common import *
IMG=Image(settings()['image'])
P=json.load(open(R+'/build/proto_names.json'));F=P['functions'];M=P['messages']
import csv
SZ={k:v.get('size',0) for k,v in functions().items()}
def mang(n):
    """Class::Method@ns.. -> plain qualified name from an MSVC mangled function name"""
    m=re.match(r'\?(\?_G|\?0|\?1|\w+@)((?:\w+@)*)@',n)
    if not m: return None
    h=m.group(1);q=[x for x in m.group(2).split('@') if x][::-1]
    t={'??_G':'~G','?_G':'~G','?0':'ctor','?1':'dtor'}.get(h,h.rstrip('@'))
    return '::'.join(q+[t])
def compare(o,sym,va):
    sec,a,b=o.extent(sym);d=bytearray(sec['data'][a:b]);n=len(d)
    base=int(va,16);sz=SZ.get(va,n) or n
    im=bytearray(IMG.read(base-0x140000000,max(n,sz)));t=[]
    for off,s,ty in sec['relocs']:
        if a<=off<b:
            k=off-a
            if 'REL32' in ty:
                add=int(ty.split('_')[1]) if ty.count('_') and ty.split('_')[-1].isdigit() else 0
                v=struct.unpack_from('<i',im,k)[0]+k+4+add+base-struct.unpack_from('<i',d,k)[0]
                t.append((k,o.symbols[s]['name'],v))
            w=8 if ty.endswith('64') and 'REL' not in ty else 4
            d[k:k+w]=im[k:k+w]
    # trailing int3/nop padding
    while len(d)>sz and d[-1] in(0xcc,0x90): d.pop()
    ok=len(d)==sz and bytes(d)==bytes(im[:len(d)])
    nd=sum(x!=y for x,y in zip(d,im))
    return ok,len(d),sz,nd,t
def main(obj,pbfile,verbose=True):
    o=Obj(obj);fs={}
    for f in o.functions(): fs.setdefault(mang(f['name']),[]).append(f)
    out=[]
    for va,e in F.items():
        m=M.get(e.get('message'))
        if not m or m['file']!=pbfile: continue
        n=e.get('name') or e['cls']+'::~G'
        if e.get('name') and n==m['cls'] : n+= '::?'
        c=fs.get(n,[])
        r=[compare(o,x,va)+(x['name'],) for x in c]
        r.sort(key=lambda x:(not x[0],x[3]+abs(x[1]-x[2])))
        out.append((va,n,r[0] if r else None))
    return o,out
if __name__=='__main__':
    o,out=main(sys.argv[1],sys.argv[2])
    for va,n,r in out: print(va,n.split('::',4)[-1],'ABSENT' if not r else ('EQUAL' if r[0] else 'diff len %d/%d bytes %d'%r[1:4]))
