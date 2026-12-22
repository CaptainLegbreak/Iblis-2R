import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import json,os,struct,collections,re,capstone,hashlib,pickle
fn=json.load(open('build/functions.json'))['functions']
def names(q): return {int(d,16) for d in os.listdir('queue/'+q) if re.fullmatch(r'[0-9A-Fa-f]+',d)} if os.path.isdir('queue/'+q) else set()
done=names('matched')|names('submitted'); att=names('attempted')
img=open(__import__('json').load(open(_o.path.expanduser('~/.iblis-2r.json')))['image'],'rb').read()
pe=struct.unpack_from('<I',img,0x3c)[0]; ns=struct.unpack_from('<H',img,pe+6)[0]; opt=struct.unpack_from('<H',img,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',img,pe+24+opt+i*40) for i in range(ns)]
def rd(va,n):
    rva=va-0x140000000
    for s in secs:
        if s[2]<=rva<s[2]+max(s[1],s[3]): o=rva-s[2]+s[4]; return img[o:o+n]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
num=re.compile(r'0x[0-9a-f]+|\b\d+\b')
def sig(va,n): return hashlib.md5('\n'.join(i.mnemonic+' '+num.sub('N',i.op_str) for i in md.disasm(rd(va,n),va)).encode()).hexdigest()
