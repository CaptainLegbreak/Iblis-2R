#!/bin/bash
# argchk.sh VA:a,b ... : counts the call sites, shows any that sets one of the arguments, then the body's first touches of each
for t in "$@"; do a=${t%:*}; python3 /home/user/s/sites.py 0x$a 200 > /tmp/ac.$a 2>&1; python3 - $t <<'P'
import re,sys
a,ar=sys.argv[1].split(':'); ar=[int(x) for x in ar.split(',')]
L=open('/tmp/ac.'+a).read(); n=0; print('=====',sys.argv[1],L.strip().split('\n')[-1])
R={0:'rcx|ecx|cx|cl',1:'rdx|edx|dx|dl',2:'r8[dwb]?',3:'r9[dwb]?'}
for b in re.split(r'^== ',L,flags=re.M)[1:]:
    ls=b.split('\n'); ins=[l for l in ls[1:] if l.strip() and not l.startswith('calls')]
    k=0
    for i,l in enumerate(ins[:-1]):
        if re.search(r'\bcall\b',l): k=i+1
    for p in ar:
        h=[l for l in ins[k:-1] if re.search(r'^\s*\S+ (?!cmp|test|j)\S+ (%s)\b'%R[p] if p<4 else r'\S+ \S+ .*\[rsp \+ 0x%x\]'%(p*8),l)]
        print('  ',ls[0][:44],'arg',p,'SETS' if h else 'unset',h[:2],'(%d since the call before)'%(len(ins)-1-k))
P
done
cd /home/claude/iblis-2r; python3 - "$@" <<'P'
import re,sys
sys.path.insert(0,'/home/claude/iblis-2r/tools'); from common import functions
FN=functions(); exec(open('/home/user/s/sites.py').read().split("t=int(sys.argv[1]")[0])
R={0:'rcx|ecx|cx|cl',1:'rdx|edx|dx|dl',2:'r8[dwb]?',3:'r9[dwb]?'}
for t in sys.argv[1:]:
    a,ar=t.split(':'); v=int(a,16); L=list(md.disasm(d[off(v):off(v)+FN['0x%016X'%v]['size']],v)); dep=0; base={}
    for i in L[:60]:
        if i.mnemonic=='push': dep+=8
        elif i.mnemonic=='sub' and i.op_str.startswith('rsp,'): dep+=int(i.op_str.split(',')[1],0)
        elif i.mnemonic=='lea' and re.match(r'(rbp|r11|rax), \[rsp',i.op_str) and i.op_str[:3] not in base:
            m=re.search(r'\[rsp(?: ([+-]) (0x[0-9a-f]+|\d+))?\]',i.op_str); x=int(m[2] or '0',0); base[i.op_str[:3]]=dep-(x if m[1]=='+' else -x)
        elif i.mnemonic=='mov' and i.op_str in('rax, rsp','r11, rsp','rbp, rsp'): base[i.op_str[:3]]=dep
        if i.mnemonic in('call','ret'): break
    base['rsp']=dep; print('body',t,len(L),'instructions',base)
    for p in map(int,ar.split(',')):
        if p<4: h=[(hex(i.address-v),i.mnemonic,i.op_str) for i in L if re.search(r'\b(%s)\b'%R[p],i.op_str) or i.mnemonic=='call'][:4]
        else: h=[(hex(i.address-v),i.mnemonic,i.op_str) for i in L for r,dp in base.items() for m in [re.search(r'\[%s \+ (0x[0-9a-f]+|\d+)\]'%r,i.op_str)] if m and dp+8+p*8<=int(m[1],0)<dp+16+p*8][:4]
        print('   arg',p,h)
P
