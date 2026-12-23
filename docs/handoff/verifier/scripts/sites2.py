# For each call site of callee, classify the dropped register/slot: SET (last write before the call is not read again
# before it: a deliberate setup), TEMP (written but then read as a temporary), NOT (not written since the previous call).
import sys, os, re
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
import capstone, json
from capstone import x86
img = Image(settings()['image'])
F = {int(r[0],16): r[1] for r in json.load(open('build/functions.json'))['functions']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
FAM = {0:{'rcx','ecx','cx','cl','ch'},1:{'rdx','edx','dx','dl','dh'},2:{'r8','r8d','r8w','r8b'},3:{'r9','r9d','r9w','r9b'}}
def regs_rw(i):
    r, w = i.regs_access()
    return {i.reg_name(x) for x in r}, {i.reg_name(x) for x in w}
for spec in sys.argv[2:]:
    callee, idx = spec.split(':'); callee = int(callee,16); idx = int(idx)
    cnt = {'SET':0,'TEMP':0,'NOT':0}; ex = []
    for f in sorted(F):
        code = img.read(f - 0x140000000, F[f])
        hits = [o for o in range(len(code)-4) if code[o] in (0xe8, 0xe9) and (f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))&0xffffffffffffffff==callee]
        if not hits: continue
        ins = list(md.disasm(code, f))
        for o in hits:
            k = next((n for n,i in enumerate(ins) if i.address==f+o), None)
            if k is None: continue
            j = k-1; res='NOT'
            while j >= 0 and k-j <= 30 and ins[j].mnemonic not in ('call','ret','jmp'):
                i = ins[j]
                if idx < 4:
                    rr, ww = regs_rw(i)
                    if ww & FAM[idx]:
                        later = any(regs_rw(ins[q])[0] & FAM[idx] for q in range(j+1,k))
                        res = 'TEMP' if later else 'SET'; break
                else:
                    off = 0x20 + 8*(idx-4)
                    if i.mnemonic.startswith('mov') and re.search(r'\[rsp \+ %s\]' % hex(off), i.op_str.split(',')[0]):
                        res = 'SET'; break
                j -= 1
            cnt[res]+=1
            if res=='SET' and len(ex)<3: ex.append('%x: %s %s' % (ins[j].address, ins[j].mnemonic, ins[j].op_str))
    print('%x idx%d' % (callee, idx), cnt, ex)
