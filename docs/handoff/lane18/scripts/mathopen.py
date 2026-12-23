"""mathopen.py : open functions of the maths block, clustered by opcode similarity to each other and to solved ones"""
import sys,os,json,re,collections
sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,capstone
os.chdir('/home/claude/iblis-2r')
pe=common.Image('/home/claude/image/d2r95032.pe'); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
F=common.functions(); R=[]
for k,f in F.items():
    a=int(k,16)
    if not 0x140EB0E20<=a<0x140ED5F90: continue
    v='%X'%a; st='M' if os.path.exists(f'queue/matched/{v}') or os.path.exists(f'queue/submitted/{v}') else 'A' if os.path.exists(f'queue/attempted/{v}') else 'U' if os.path.exists(f'queue/untried/{v}.json') else '-'
    if os.path.exists(f'queue/claimed/{v}.json'): st='C'
    I=list(md.disasm(pe.read(a-0x140000000,f['size']),a)); ops=[i.mnemonic for i in I]
    R.append((f['size'],v,st,ops,[i.op_str for i in I if i.mnemonic in('call','jmp') and i.op_str.startswith('0x') and not a<=int(i.op_str,16)<a+f['size']]))
R.sort(); import difflib
def sim(a,b):
    ca,cb=collections.Counter(a),collections.Counter(b); return 2*sum((ca&cb).values())/(len(a)+len(b))
S=[r for r in R if r[2] in 'M']
for s,v,st,ops,calls in R:
    if st in 'M': continue
    d=None
    try: d=json.load(open(f'queue/attempted/{v}/history.json'))[-1].get('distance')
    except Exception: pass
    near=sorted(((round(sim(ops,r[3]),2),r[1]) for r in S),reverse=True)[:2]
    fam=[(r[1]) for r in R if r[1]!=v and r[2] not in 'M' and sim(ops,r[3])>.93]
    top=[m for m,_ in collections.Counter(o for o in ops if o not in('mov','movaps','add','lea','cmp','jmp','movss','movups')).most_common(5)]
    print(s,v,st,d,near,len(fam),fam[:3],calls[:2],top)
print(collections.Counter(r[2] for r in R))
