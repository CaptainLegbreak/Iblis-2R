# my own sequences for hoisted_setup: bytes assembled by hand, A/B reviewed for rcx, C for rdx only
import sys; sys.path.insert(0,sys.argv[1]+'/tools')
from common import *
import ltcg,capstone
A,B,C=0x1000,0x2000,0x3000
ltcg.reviewed=lambda:{A:{0},B:{0,2},C:{1}}
H=bytes.fromhex
call=lambda x:b'\xe8'+bytes([{A:1,B:2,C:3}[x]])+b'\0\0\0'; tail=lambda x:b'\xe9'+bytes([{A:1,B:2,C:3}[x]])+b'\0\0\0'
ext=b'\xe9\x09\0\0\0'   # a tail jump with a relocation to something unmarked
M={call(x):x for x in (A,B,C)}; M.update({tail(x):x for x in (A,B,C)})
def run(setup,mid,p1,p2,j0=0,p=0):
    code=setup+mid+bytes([0x74,len(p1)])+p1+p2+b'\xc3'
    I=list(ltcg._md().disasm(code,0))
    r=ltcg.hoisted_setup(I,j0,p,lambda i:M.get(bytes(i.bytes)) if i.mnemonic in('call','jmp') and i.size==5 else None)
    return [hex(I[k].address) for k in r] if r else None
lea,xor,mov,t=H('488d4c2448'),H('33c9'),H('488bcb'),H('84c0')
R=b'\xc3'
cases=[('good: call/call',lea,t,call(A)+R,call(B),1),('good: call/tail',lea,t,call(A)+R,tail(B),1),('good: mov imm',H('b905000000'),t,call(A)+R,call(B),1),('good: xor with flags reset',xor,t,call(A)+R,call(B),1),
 ('ret on fallthrough',lea,t,R,call(B),0),('shl by cl',lea,t,H('d3e0')+call(A)+R,call(B),0),('rep movsb',lea,t,H('f3a4')+call(A)+R,call(B),0),('store of ecx',lea,t,call(A)+R,H('890a')+call(B),0),
 ('cl compared',lea,t,call(A)+R,H('80f900')+call(B),0),('address through rcx',lea,t,call(A)+R,H('8b01')+call(B),0),('index rcx',lea,t,call(A)+R,H('8b048b')+call(B),0),('partial write cl',lea,t,call(A)+R,H('b101')+call(B),0),
 ('push rcx',lea,t,call(A)+R,H('51')+call(B),0),('int3',lea,t,call(A)+R,b'\xcc'+call(B),0),('unreviewed tail',lea,t,call(A)+R,tail(C),0),('jcc after',lea,t,call(A)+R,H('7500')+call(C),0),
 ('call qword [rax]',lea,t,call(A)+R,H('ff10')+call(B),0),('jmp [rax]',lea,t,call(A)+R,H('ff20'),0),
 ('xor then sete',xor,b'',call(A)+R,call(B),0),('xor, setz after branch by jrcxz',lea,t,H('e300')+call(A)+R,call(B),0),
 ('xor; inc; jb',xor,H('ffc0')+H('7200')+t,call(A)+R,call(B),0),('xor; cmov',xor,H('0f44c2')+t,call(A)+R,call(B),0),('xor; adc',xor,H('83d000')+t,call(A)+R,call(B),0),('xor; lahf',xor,H('9f')+t,call(A)+R,call(B),0),('xor; pushfq',xor,H('9c')+t,call(A)+R,call(B),0),
 ('mov cl,imm',H('b105'),t,call(A)+R,call(B),0),('movzx ecx',H('0fb6c8'),t,call(A)+R,call(B),0),('mov rcx,[mem]',H('488b0b'),t,call(A)+R,call(B),0),('lea rcx,[rcx+1]',H('488d4901'),t,call(A)+R,call(B),0),('add',H('4883c101'),t,call(A)+R,call(B),0),('pop rcx',H('59'),t,call(A)+R,call(B),0),('mov ecx,ecx',H('8bc9'),t,call(A)+R,call(B),0),('xchg',H('4887d9'),t,call(A)+R,call(B),0),
 ('mov rcx, cr/seg rcx',H('8cd9'),t,call(A)+R,call(B),0),('cpuid',lea,t,H('0fa2')+call(A)+R,call(B),0),('syscall',lea,t,H('0f05')+call(A)+R,call(B),0),
 ('loop insn',lea,t,H('e200')+call(A)+R,call(B),0),('external unmarked tail, then a good call',lea,t,ext,call(B),0),('external unmarked jump first',lea,ext+t,call(A)+R,call(B),0),('no branch',lea,b'',b'',b'',0)]
bad=0
for n,s,m,a,b,w in cases:
    try: r=run(s,m,a,b)
    except Exception as e: r='EXC %r'%e
    ok=bool(r)==bool(w); bad+=not ok; print('ok ' if ok else 'BAD',n,r)
print('bad',bad)
print('unmarked external jump, field 0 (as a relocated jump has):', run(lea,t,b'\xe9\0\0\0\0',call(B)))
print('unmarked conditional external', run(lea,t,H('0f8500000000')+call(A)+R,call(B)))
