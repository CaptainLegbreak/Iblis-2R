# reads the settings of every member out of the image: dec.py VA
import sys; _a=sys.argv; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
import dasm,capstone,struct,re,rg
from capstone import x86 as X
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); MD.detail=True
def rdv(a,n): return dasm.rd(a,n)
def cs(a):
    try: s=rdv(a,6000).split(b'\0')[0].decode('latin1')
    except Exception: return None
    return s
ALLOC=0x141DE7268; FREE=0x141DE7278
COPY={0x140F075D0:'num',0x140F07850:'sw',0x140F801A0:'v4',0x140F97910:'v2'}; VCT={0x140F5D350:('Vec2Settings',8),0x140F07F10:('Vec3Settings',12),0x140F5D2B0:('Vec4Settings',16),0x140F69940:('PinSettings',0)}; NT={}; TS=[None]; LS=[None]; RX={}; BASE=set(); FM=[0]; LATE={0x140F072B0:'<<',0x140F07210:'<<',0x140F69800:'named',0x140F6BC30:'cap',0x140F6BCB0:'hidden',0x140F6BC70:'kind',0x140F07240:'apply',0x140F69CE0:'push',0x1407EEC90:'base',0x1407E3050:'fmax',0x140F6BD30:'switch',0x140F07260:'<<',0x140F07290:'apply',0x140F5C310:'h38',0x140F5C290:'h08',0x140F6BF70:'start4',0x140F6BFB0:'low4',0x140F9C150:'<<',0x140F7FEF0:'<<',0x140F7FF20:'apply'}; JOIN={0x140F07AF0:'num',0x140F07D70:'sw',0x1407EED70:'base',0x140F69BA0:'text',0x140F07C20:'v3',0x140F803B0:'v4',0x140F69D70:'pin',0x140F97A70:'v2'}
class St: pass
def fl_(f):
    s=repr(f) if f==int(f) and abs(f)<1e6 else '%.9g'%f
    for p in range(1,10):
        t='%.*g'%(p,f)
        if struct.pack('<f',float(t))==struct.pack('<f',f): s=t; break
    return s+('' if '.' in s or 'e' in s else '.0')+'f'
def reg(n):
    m={'eax':'rax','ebx':'rbx','ecx':'rcx','edx':'rdx','esi':'rsi','edi':'rdi','ebp':'rbp'}
    if n in m: return m[n]
    m2=re.match(r'(r\d+)[dwb]$',n)
    if m2: return m2.group(1)
    return {'al':'rax','bl':'rbx','cl':'rcx','dl':'rdx','sil':'rsi','dil':'rdi'}.get(n,n)
def dec(va):
    code=rdv(va,dasm.F[va]); NT.clear(); R={'rsp':('sp',0),'rcx':('obj',0)}; M={}; EX={}; NM={}; PD=[None]; LV=[None]; out=[]; nret=0; cur=None
    def ea(op,ins):
        m=op.mem
        if m.base==X.X86_REG_RIP: return ('abs',ins.address+ins.size+m.disp)
        b=R.get(reg(ins.reg_name(m.base))) if m.base else None
        if m.index: return None
        if b and b[0]=='cls': return ('cls',m.disp)
        if b and b[0] in('sp','obj','ret','abs','imm') : return (b[0],b[1]+m.disp)+tuple(b[2:])
        return None
    def expr(slot,depth=0):
        if slot in EX: return EX[slot]
        g=lambda o: M.get(slot+o)
        fl=g(0); p60=g(0x60); L=[]
        if slot in NT:
            ty,sz=NT[slot]
            if ty=='TextSettings': return 'TextSettings("%s")'%sz if isinstance(sz,str) else 'TextSettings(?%s)'%(sz,)
            if not sz:
                for h in (0x08,0x18,0x28,0x38):
                    f=g(h+8)
                    if f and f[0]=='abs': return '%s((Handler%X*)sub_%016X)'%(ty,h,f[1])
                return ty+'(?)'
            w={1:0,2:1,4:2}.get(fl[1] if fl and fl[0]=='imm' else None)
            if w is None: return '%s(?%s)'%(ty,fl)
            v=g(0x68+sz*w)
            q4=[g(0x68+sz*w+4*i) for i in range(sz//4)]
            if v and v[0]=='imm' and all(x and x[0]=='imm' for x in q4) and any(x!=v for x in q4): return '%s(%d, %s(%s))'%(ty,w,ty[:4],', '.join(val(x) for x in q4))
            vv='%s(%s)'%(ty[:4],', '.join(val(('flt',x)) for x in struct.unpack('<%d%s'%(sz//4,'f'),rdv(v[1],sz)))) if v and v[0]=='ld' and v[1]<0x1419D0000 else 'g_%016X'%v[1] if v and v[0]=='ld' else '%s(sub_0000000140EDB560())'%ty[:4] if v==('ninf',) else '%s(PlusInfinity())'%ty[:4] if v==('imm',0x7f800000) else '%s(%s)'%(ty[:4],val(v))
            return '%s(%d, %s)'%(ty,w,vv)
        cap=g(0x58); fn=g(0x10); n50=g(0x50)
        if p60==('sp',slot+0x78):
            if slot in NM: return 'NumberSettings(%s)'%NM[slot]
            f=fl[1] if fl and fl[0]=='imm' else None
            if f==3: return 'NumberSettings(BETWEEN, %s, %s)'%(val(g(0x68)),val(g(0x6c)))
            w={1:0,2:1,4:2}.get(f); v=g(0x68+4*w) if w is not None else None
            return 'NumberSettings(%s, %s)'%(w,val(v)) if w is not None else 'NumberSettings(?%s)'%(fl,)
        if p60==('sp',slot+0x70):
            v=M.get(slot+0x6a); return 'SwitchSettings(%s)'%({('imm',0):'false',('imm',1):'true'}.get(v,v)) + ('' if fl==('imm',4) else '/*flags %s*/'%(fl,))
        if cap and cap[0]=='abs': return 'Settings("%s")'%(cs(cap[1]) or '').replace('\\','\\\\').replace('"','\\"')
        if fn and fn[0]=='abs': return 'Settings((void*)sub_%016X)'%fn[1]
        for h in (0x18,0x28,0x38):
            f=g(h+8)
            if f and f[0]=='abs': return 'Settings((Handler%X*)sub_%016X)'%(h,f[1])
        if fl and fl[0]=='imm' and fl[1]==8: return 'Settings(%s)'%val(n50)
        if fl==('imm',16): return 'Settings(HIDDEN)'
        x={hex(o):M[slot+o] for o in range(0,0x90) if M.get(slot+o) not in(None,('imm',0))}
        return '?slot%X%s'%(slot&0xffffffff,x)
    def val(v):
        if v is None: return '?'
        if v[0]=='imm': return str(v[1])
        if v[0]=='flt':
            f=v[1]; s=repr(f) if f==int(f) and abs(f)<1e6 else '%.9g'%f
            for p in range(1,10):
                t='%.*g'%(p,f)
                if struct.pack('<f',float(t))==struct.pack('<f',f): s=t; break
            return s+('' if '.' in s or 'e' in s else '.0')+'f'
        return str(v)
    def st(off,sz,v):
        for k in list(M):
            if off<=k<off+sz: del M[k]
        if off in EX: del EX[off]
        if v and v[0]=='from': EX[off]=v[1]
        if off in NM and sz<=8 and False: del NM[off]
        if v==('imm',0) and sz>4:
            for k in range(0,sz,4): M[off+k]=('imm',0)
        else: M[off]=v
        if sz==16 and v!=('imm',0): M[off]=v
    for ins in MD.disasm(code,va):
        n=ins.mnemonic; o=ins.operands
        if n=='push': R['rsp']=('sp',R['rsp'][1]-8); continue
        if n in('sub','add') and o[0].type==X.X86_OP_REG and ins.reg_name(o[0].reg)=='rsp' and o[1].type==X.X86_OP_IMM: R['rsp']=('sp',R['rsp'][1]+(-1 if n=='sub' else 1)*o[1].imm); continue
        if n=='sub' and ins.reg_name(o[0].reg)=='rsp' and o[1].type==X.X86_OP_REG:
            R['rsp']=('sp',R['rsp'][1]-last_eax); continue
        if n=='mov' and o[0].type==X.X86_OP_REG and ins.reg_name(o[0].reg)=='eax' and o[1].type==X.X86_OP_IMM: last_eax=o[1].imm
        if n in('mov','movdqa','movdqu','movups','movaps','movss','movzx','movabs','movsd'):
            d,s=o[0],o[1]
            if s.type==X.X86_OP_IMM: v=('imm',s.imm&(0xffffffff if s.imm>0 else 0xffffffffffffffff))
            elif s.type==X.X86_OP_REG: v=R.get(reg(ins.reg_name(s.reg)))
            else:
                a=ea(s,ins)
                if a and a[0]=='sp' and PD[0] is not None and n in('movups','movaps','movdqu','movdqa') and M.get(a[1]) and M[a[1]][0] in('abs','ld'):
                    NM[PD[0]]='"%s", %s'%(cs(M[a[1]][1]),val(M.get(a[1]+8))) if M[a[1]][0]=='abs' else 'g_%016X, %s'%(M[a[1]][1],val(M.get(a[1]+8))); PD[0]=None
                if a and a[0]=='sp': v=('from',EX[a[1]]) if a[1] in EX else M.get(a[1])
                elif a and a[0]=='abs' and n=='movss': v=('flt',struct.unpack('<f',rdv(a[1],4))[0])
                elif a and a[0]=='abs': v=('ld',a[1])
                elif a and a[0]=='ret' and a[1]==0x20: v=('cls',0)
                elif a and a[0]=='imm' and a[1]==0x20: v=('cls',0)
                else: v=None
            if d.type==X.X86_OP_REG: R[reg(ins.reg_name(d.reg))]=v
            else:
                a=ea(d,ins)
                if a and a[0]=='sp':
                    if n=='movss' and v==('imm',0): v=('flt',0.0)
                    if v is None and n=='movss': v=('flt?',)
                    st(a[1],d.size,v)
                elif a and a[0]=='cls':
                    if a[1]==8 and v and v[0]=='abs': out.append(('cat',cs(v[1])))
                elif d.mem.base and R.get(reg(ins.reg_name(d.mem.base)))==('cls',0) and d.mem.disp==8 and v and v[0]=='abs': out.append(('cat',cs(v[1])))
            continue
        if n in('xor','xorps') and o[0].type==X.X86_OP_REG and o[1].type==X.X86_OP_REG and o[0].reg==o[1].reg: R[reg(ins.reg_name(o[0].reg))]=('imm',0); continue
        if n=='lea':
            a=ea(o[1],ins); r=reg(ins.reg_name(o[0].reg)); m=o[1].mem
            if not a and m.base:
                b=R.get(reg(ins.reg_name(m.base)))
                if b and b[0]=='imm' and not m.index: a=('imm',b[1]+m.disp)
            R[r]=a; continue
        if n=='call':
            t=o[0].imm if o[0].type==X.X86_OP_IMM else None; c,d,r8,r9=[R.get(x) for x in('rcx','rdx','r8','r9')]
            if t==0x14156ED20: continue
            nret+=1; at=ins.address-va
            if t is None or t in(0x1407EA2B0,0x1407EA5F0,0x1407E9A20,0x1407EA300,0x1407E2F70,0x1407E3030,0x14156DEB0,0x1407ECE20,0x1407E3970,0x1403264A0): out.append(('.',)) if 0 else None
            elif t in VCT and c and c[0]=='sp':
                for k in list(M):
                    if c[1]<=k<c[1]+(0x90 if t==0x140F5D350 else 0xb0): del M[k]
                EX.pop(c[1],None); NT[c[1]]=VCT[t]
            elif t in(0x14061D0E0,0x1407E9E90,0x140F028E0,0x140F02890,0x140F5CFC0,0x140F5D010): pass
            elif t in LATE:
                k=LATE[t]; A=lambda x: expr(x[1]) if x and x[0]=='sp' else RX.get(x[2]) if x and x[0]=='ret' else None
                iv=lambda x: M.get(x[1]) if x and x[0]=='sp' else x
                if k=='<<': RX[nret]='%s << %s'%(A(d),A(r8)); EX[c[1]]=RX[nret]
                elif k=='named':
                    v=iv(r8); RX[nret]='LateNamed(%s, %s)'%('"%s"'%cs(d[1]) if d and d[0]=='abs' else 'g_%016X'%d[1] if d and d[0]=='ld' else d,val(v) if v else '?')
                    EX[c[1]]=RX[nret]
                elif k=='cap': RX[nret]='LateCaption("%s")'%(cs(d[1]) or '').replace('\\','\\\\').replace('"','\\"').replace('\n','\\n'); EX[c[1]]=RX[nret]
                elif k=='hidden': RX[nret]='LateHidden()'; EX[c[1]]=RX[nret]
                elif k=='kind': RX[nret]='LateKind(%s)'%val(d); EX[c[1]]=RX[nret]
                elif k in('start','low','high'): RX[nret]='Late%s(%s)'%(k.capitalize(),val(iv(d)) if iv(d) else 'sub_00000001407E3050()' if FM[0] else '?'); EX[c[1]]=RX[nret]
                elif k=='switch': RX[nret]='LateSwitch(%s)'%{('imm',0):'false',('imm',1):'true'}.get(iv(d),iv(d)); EX[c[1]]=RX[nret]
                elif k in('start4','low4'):
                    q=[M.get(d[1]+4*i) for i in range(4)] if d and d[0]=='sp' else [None]*4
                    if q[0] and q[0][0]=='ld': q=[('flt',x) for x in struct.unpack('<4f',rdv(q[0][1],16))]
                    RX[nret]='Late%s4(%s)'%(k[:-1].capitalize(),', '.join(val(x) if x else '?' for x in q)); EX[c[1]]=RX[nret]
                elif k in('h38','h08'): v=iv(d); RX[nret]='LateHandler%s(%s)'%(k[1:],'sub_%016X'%v[1] if v and v[0]=='abs' else v); EX[c[1]]=RX[nret]
                elif k=='apply': out.append(('apply',A(d),'late',c))
                elif k=='push':
                    v=M.get(r8[1]); w=M.get(r8[1]+8); sl=c[1]-0x78
                    EX[sl]=('NumberSettings(PUSHB, ' if sl in BASE else 'NumberSettings(PUSH, ')+'%s, %s)'%('"%s"'%cs(v[1]) if v and v[0]=='abs' else 'g_%016X'%v[1] if v and v[0]=='ld' else v,val(w)); 
                elif k=='base': BASE.add(c[1])
                elif k=='fmax': FM[0]=1
                R_=1
            elif t==0x1407E4900: TS[0]=cs(d[1]) if d and d[0]=='abs' else d
            elif t==0x1407EA790: NT[c[1]]=('TextSettings',TS[0]); TS[0]=None; EX.pop(c[1],None)
            elif t==0x140EDB560 or t in VCT and not(c and c[0]=='sp'): pass
            elif t in(0x140F07000,0x140F696D0) and r8 and r8[0]=='sp':
                EX[c[1]]='%s.With(%s)'%(expr(d[1]) if d[0]=='sp' else LV[0],expr(r8[1])); LV[0]=EX[c[1]]
            elif t==0x140F76B20:
                EX[c[1]]='%s.Out(%s)'%(expr(d[1]) if d and d[0]=='sp' else LV[0],expr(r8[1]) if r8 and r8[0]=='sp' else '?'); LV[0]=EX[c[1]]
            elif t in(0x140F6BE30,0x140F6BE80):
                v=M.get(d[1]); v=('flt',struct.unpack('<f',struct.pack('<I',v[1]&0xffffffff))[0]) if v and v[0]=='imm' else v or ('flt',0.0)
                if not M.get(d[1]) and FM[0] and t==0x140F6BE30: v='FM'
                EX[c[1]]=LV[0]='%s(%s)'%('NumberStart' if t==0x140F6BE30 else 'NumberLowest','sub_00000001407E3050()' if v=='FM' else val(v)); NM.pop(c[1],None); RX[nret]=LV[0]
                if t==0x140F6BE30: LS[0]=LV[0]
            elif t in COPY: 
                if d is None and c and c[0]=='sp' and LS[0]: EX[c[1]]=LS[0]; c=None
                if d and d[0]=='ret' and LV[0] and c and c[0]=='sp': EX[c[1]]=LV[0]; d=None; c=None
                if c is None: pass
                elif c and d and c[0]=='sp' and d[0]=='sp': EX[c[1]]=expr(d[1]); 
                else: out.append(('copy?',hex(at),c,d))
            elif t in JOIN:
                e=expr(d[1]) if d and d[0]=='sp' else LV[0] if JOIN[t] in('v3','text') or d and d[0]=='ret' and LV[0] else str(d)
                if c and c[0]=='sp': EX[c[1]]='%s.With(%s)'%(expr(c[1]),e)
                else: out.append(('apply',e,JOIN[t],c))
            elif t==0x140816520:
                sl=c[1]-0x78 if c and c[0]=='sp' else None
                PD[0]=sl; NM[sl]='?'
            elif t==0x1407ECDB0: out.append(('add',))
            elif t==0x140F80050: out.append(('call',t,at,c,'Annotations',r8,r9))
            elif t==0x140F072E0 and d and d[0]=='ret' and d[2] in RX: out.append(('call',t,at,c,None,RX[d[2]],r9))
            else: out.append(('call',t,at,c,(cs(r8[1]) if r8 and r8[0]=='abs' else cs(d[1]) if d and d[0]=='abs' else r8),expr(d[1]) if d and d[0]=='sp' else d,r9))
            for x in ('rcx','rdx','r8','r9','r10','r11'):
                if not(t in LATE and LATE[t] in('cap','hidden','kind','fmax','start','low','high') and x in('r9','r10','r11')+(('rdx','r8') if LATE[t]=='hidden' else ()) or t in(0x140F6BE30,0x140F6BE80) and x in('r9','r10','r11')): R[x]=None
            R['rax']=('ret',0,nret)
            nin=t==0x140EDB560
            for x in list(R):
                if re.match(r'xmm[0-5]$',x): R[x]=None
            if nin: R['xmm0']=('ninf',)
            continue
        if n=='shufps': continue
        if n in('cmp','test','nop','ret') or n[0]=='j': continue
        if o and o[0].type==X.X86_OP_REG and n!='pop': R[reg(ins.reg_name(o[0].reg))]=None
    return out
if __name__=='__main__':
    for v in _a[1:]:
        print('==',v)
        for e in dec(int(v,16)): print('  ',*[('%X'%x if isinstance(x,int) and x>0x140000000 else str(x)[:400]) for x in e])
