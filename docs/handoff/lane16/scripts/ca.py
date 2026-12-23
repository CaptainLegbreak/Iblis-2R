import sys,pickle
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.skipdata=True
R=pickle.load(open('/root/sweep/x.pkl','rb'))
SZ={l[0]:l[1] for l in X.L}
for t in map(lambda s:int(s,16),sys.argv[1:]):
    b=X.D[X.off(t-X.B):X.off(t-X.B)+SZ[t]]; ins=list(md.disasm_lite(b,t))
    push=0;fr=0
    for q in ins[:20]:
        if q[2]=='push': push+=8
        if q[2]=='sub' and q[3].startswith('rsp,'): fr=int(q[3].split(',')[1],16)
    print('== %X size %d frame %X push %X: first stack arg at rsp+%X'%(t,SZ[t],fr,push,fr+push+0x28))
    for x in R:
        if x[0]==t and x[1] in('call','jmp'):
            a=x[2]; f=next(l[0] for l in reversed(X.L) if l[0]<=a); pre=list(md.disasm_lite(X.D[X.off(f-X.B):X.off(a-X.B)],f))[-14:]
            print(' from %X in %X: '%(a,f)+' ; '.join(q[2]+' '+q[3] for q in pre if 'rsp' in q[3] or any(r in q[3].split(',')[0] for r in('rcx','rdx','r8','r9','ecx','edx','xmm'))))
    print('   stack:', [hex(q[0])+' '+q[2]+' '+q[3] for q in ins if 'rsp' in q[3] and q[2] in('mov','lea','movzx','cmp') and '0x' in q[3]][:14], [q[3] for q in ins if 'rbp + 0x' in q[3]][:10])
print(len(R), type(R[0][0]), R[0]); print([x for x in R if x[1]=='call' and x[0]==0x140806d20][:3])
