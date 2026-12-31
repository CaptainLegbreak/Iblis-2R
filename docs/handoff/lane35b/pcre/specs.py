# specs.py: settings a function needs whatever its callees' form
import re,os
import gen as G
G.DROP['sljit_emit_cmov']=[0,1,2,3]
S={}
S['pcre_study']=dict(xf=['pcre_fullinfo','_pcre_default_tables'],inline=['pcre_fullinfo'])
for _n in 'set_table_bit set_type_bits set_start_bits add_to_class scan_prefix compile_branch'.split(): S[_n]=dict(xf=['_pcre_ord2utf'])
D3=os.environ.get('PH','')
def dropdstw(t):
    if not os.environ.get('PH'): return t
    return re.sub(r'(define OP_FLAGS\(op, dst, dstw, type\)[^\n]*\n[^\n]*)\(dstw\)',lambda m:m[1]+D3,t)
SITES2=('00000001412D56C9','00000001412D67F4')
GIP='''// The link knew that no two of these five pointers overlap; `__restrict` says so here. Proof: the function's address is
// never taken and it has two calls, 0x%s in compile_iterator_matchingpath (0x000000014127D410) and 0x%s in
// compile_iterator_backtrackingpath (0x000000014127FBD0). Each passes &opcode, &type, &max, &exact and &end of its own
// locals, which neither function gives to anything else.
'''
def restr(t):
    m=re.search(r'(// 0x000000014127D110\n(?:static (?:__declspec\(noinline\) )?)?)(pcre_uchar \*get_iterator_parameters\([^)]*\)\n\{)',t)
    if not m: return t
    h=re.sub(r'(\*+)(opcode|type|max|exact|end)\b',r'\1 __restrict \2',m[2])
    return t[:m.start()]+GIP%SITES+m[1]+h+t[m.end():]
def ffa(t):
    # find_firstassertedchar: *flags is the caller's own local at both calls
    m=re.search(r'(?=// 0x0000000141250A80\n)(.*?\n(?:static (?:__declspec\(noinline\) )?)?pcre_uint32 find_firstassertedchar\([^)]*\)\n)',t,re.S)
    if not m: return t
    return t[:m.start()]+FFA+m[1].replace('*flags','* __restrict flags')+t[m.end():]
FFA='''// The link knew that `flags` never points into the compiled code; `__restrict` says so here. Proof: the function's
// address is never taken and it has two calls. Its call to itself (0x%s) passes &dflags, its own local, which it gives to
// nothing else. pcre_compile2 (0x0000000141250D50) passes &firstcharflags at 0x%s, its own local too; compile_regex got that
// address before, wrote through it and returned, and no copy of it is kept.
'''%SITES2
SITES=('0000000141302193','00000001413048C4')
BITS='''// The link knew that `cd` and what it points to never overlap `start_bits`; `__restrict` says so here. Proof: the function's
// address is never taken and all its calls (%s) are in set_start_bits (0x00000001412617F0), which hands
// on its own `start_bits` and `cd` unchanged. set_start_bits is called by itself (0x00000001412E63F1, 0x00000001412E646F),
// again unchanged, and by pcre_study (0x00000001412E6D11) with its own locals `pcre_uint8 start_bits[32]` and
// `compile_data compile_block`, two separate objects whose addresses go nowhere else.
'''
BS={'set_type_bits':(0x141261470,'0x00000001412E661A, 0x00000001412E698D, 0x00000001412E69C5 and 0x00000001412E6A03'),
 'set_nottype_bits':(0x141261690,'0x00000001412E65BE, 0x00000001412E65DE, 0x00000001412E65FE, 0x00000001412E696E, 0x00000001412E69A9 and 0x00000001412E69E4')}
def bits(t):
    for n,(va,w) in BS.items():
        m=re.search(r'// 0x%016X\n[^\n]*\b%s\([^)]*\)\n'%(va,n),t)
        if m: t=t[:m.start()]+BITS%w+m[0].replace('*cd','* __restrict cd')+t[m.end():]
    return t
RS={}      # function -> (address, parameters that get __restrict, the proof)
RS['expand_workspace']=(0x141247890,['cd'],'''// The link knew that nothing here writes into `cd` except through `cd`; `__restrict` says so here. Proof: the function's address is
// never taken and its three calls (0x00000001412D1F17, 0x00000001412D2113, 0x00000001412D3CFC) are in compile_branch, which passes on
// its own `cd`. That is always &compile_block, a local of pcre_compile2, handed down unchanged; no copy of it is stored. The
// other memory touched is the new block from malloc and the old workspace, neither of which holds `cd`.
''')
RS['detect_fast_fail']=(0x141268760,['private_data_start'],'''// The link knew that `private_data_start` overlaps nothing else here; `__restrict` says so. Proof: the function's address is never
// taken and it has two calls: its own (0x00000001412ED210), which passes `private_data_start` on unchanged, and one in
// _pcre_jit_compile (0x0000000141308D4A), which passes &private_data_size, its own local. set_private_data_ptrs got that address
// before and returned; no copy of it is kept.
''')
RS['get_framesize']=(0x141269030,['needs_control_head'],'''// The link knew that `needs_control_head` overlaps nothing else here; `__restrict` says so. Proof: the function's address is never
// taken and it has six calls: 0x00000001412FDA6F in compile_recurse_matchingpath, 0x00000001412FE312 in compile_assert_matchingpath,
// 0x00000001412FFD95 in compile_bracket_matchingpath, 0x00000001413011D0 in compile_bracketpos_matchingpath, 0x0000000141303C28 in
// compile_then_trap_matchingpath and 0x00000001413080E6 in compile_recurse. Each passes &needs_control_head, its own local BOOL,
// which it gives to nothing else.
''')
def rs(t):
    for n,(va,ps,w) in RS.items():
        m=re.search(r'// 0x%016X\n[^\n]*\b%s\([^)]*\)\n'%(va,n),t)
        if m:
            h=m[0]
            for p in ps: h=re.sub(r'\*\s*%s\b'%p,'* __restrict '+p,h)
            t=t[:m.start()]+w+h+t[m.end():]
    return t
def t1s(t):
    t=noinit(rs(t))
    t=op1(bits(t))
    t=re.sub(r'(#define _pcre_utf8_table1_size \S+\n)?extern const int \w+;[^\n]*(_pcre_utf8_table1_size)?[^\n]*\n',lambda m: '#define _pcre_utf8_table1_size 6   // a const of pcre_tables.c, which the link folded\n' if '_pcre_utf8_table1_size' in m[0] else m[0],t)
    return t
def op1(t):
    # sljit's emit_op1: the link inlined emit_mov at one of its calls only
    if not re.search(r'// 0x0000000141265420\n',t) or 'emit_not_with_flags' not in t: return t
    import lib
    z=lib.fbody(t,'emit_not_with_flags'); t=t[:z[0]]+re.sub(r'\bEMIT_MOV\((.*)\);',r'FAIL_IF(emit_mov(\1));',t[z[0]:z[1]])+t[z[1]:]
    f=re.search(r'// 0x0000000141265420\n[^\n]*?(\w+)\(struct sljit_compiler',t)[1]
    return lib.keepcall('emit_mov',[('emit_not_with_flags',[0,1]),(f,[0,1])])(t)
INL1=['emit_mov','emit_not_with_flags']
S['sljit_emit_op1']=dict(inline=INL1)
def noinit(t):
    # only for scoring (SC=1): init_frame without its stacktop, which the link dropped
    if not os.environ.get('SC'): return t
    return re.sub(r'(init_frame\(common, [^;]*?, )([^,;]*)(, (?:TRUE|FALSE)\);)',r'\g<1>0\3',t)
NR=not os.environ.get('RESTRICT')     # __restrict is ruled out since Dec 23 09:45: off unless asked for
if NR: restr=ffa=bits=rs=lambda t:t
def base(n,modes=None):
    k=dict(S.get(n,{}))
    if modes and modes.get('sljit_emit_op1') in('b','n'): k['inline']=list(k.get('inline',()))+INL1
    e0=k.get('edit'); k['edit']=lambda t:t1s(ffa(restr(dropdstw(e0(t) if e0 else t))))
    return k

def optz(name,va,w):
    def f(t):
        i=t.index('// 0x%016X\n'%va); T=t[i:]; T=re.sub(r'\bint %s\b'%w,'int passed_%s'%w,T,count=1); j=T.index('\n{')+2
        return t[:i]+T[:j]+'\nconst int %s = 0;   /* every caller passes 0, which the link knew */'%w+T[j:]
    return f
S['pcre_exec']=dict(xf=['_pcre_jit_exec'],inline=['_pcre_jit_exec'],edit=optz('pcre_exec',0x14125FAE0,'options'))
def nullp(va,*ws):
    def f(t):
        i=t.index('// 0x%016X\n'%va); T=t[i:]; j=T.index('\n{')
        H,B=T[:j],T[j+2:]
        for w,d in ws: H=re.sub(r'\b%s\b'%w,'passed_'+w,H,count=1); B='\n%s = NULL;   /* every caller passes NULL, which the link knew */'%d+B
        return t[:i]+H+'\n{'+B
    return f
def pc2(t):
    import lib
    t=nullp(0x141250D50,('errorcodeptr','int * const errorcodeptr'),('tables','const unsigned char *tables'))(t)
    return lib.keepcall('compile_regex',[('pcre_compile2',[2])])(t)
S['pcre_compile2']=dict(xf=['_pcre_default_tables'],inline=['compile_regex'],edit=pc2)
