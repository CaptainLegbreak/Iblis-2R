# gen.py: build a self-contained unit for one PCRE function
import sys,re,os,pickle,json
sys.path.insert(0,'/root/pcre'); import slice as S
MAP=pickle.load(open('/root/pcre/map.pkl','rb')); SY=pickle.load(open('/root/pcre/syms.pkl','rb'))
FN={n:v for n,(v,f) in MAP.items() if n!='?'}; FN['_pcre_ord2utf']=0x141262A10; FN['get_class_iterator_size']=0x141268900
XF={'pcre_fullinfo':'pcre_fullinfo','_pcre_OP_lengths':'pcre_tables','_pcre_ord2utf':'pcre_ord2utf8','_pcre_default_tables':'pcre_chartables','_pcre_ucp_gentype':'pcre_tables','_pcre_utf8_table1':'pcre_tables','_pcre_utf8_table2':'pcre_tables','_pcre_utf8_table3':'pcre_tables','_pcre_xclass':'pcre_xclass','_pcre_is_newline':'pcre_newline','_pcre_was_newline':'pcre_newline','_pcre_valid_utf':'pcre_valid_utf8','_pcre_jit_exec':'pcre_jit_compile','_pcre_utf8_table1_size':'pcre_tables'}
FN['sljit_free_exec']=FN['sljit_free_code']
FN['jit_machine_stack_exec']=0x141285D40
DROP={'sljit_emit_fast_enter':[0,1]}
EXTRA={}                # name -> address of further data
try: EXTRA=json.load(open('/root/pcre/extra.json'))
except Exception: pass
SIZES=json.load(open('/root/pcre/sizes.json'))
REG=json.load(open('/home/claude/iblis-2r/build/registry.json'))
HDR={'<string.h>':'memcpy memmove memcmp memset strlen strcmp strncmp strchr'.split(),'<stdlib.h>':'malloc free realloc'.split(),'<stddef.h>':['size_t','NULL','offsetof'],
 '<limits.h>':['INT_MAX','INT_MIN','UINT_MAX','CHAR_BIT','UCHAR_MAX'],'<ctype.h>':['isdigit','isspace','isxdigit','tolower','toupper'],'<intrin.h>':['__cpuid','__cpuidex'],'<assert.h>':[]}
_I={}
def load(f):
    if f not in _I:
        p='/root/pcre/items_%s.pkl'%f
        if os.path.exists(p): _I[f]=pickle.load(open(p,'rb'))
        else:
            I=S.items(S.R+'/%s.c'%f); _I[f]=[(i.kind,i.names,i.text,i.clean,i.file,i.line,i.refs,i.body) for i in I]; pickle.dump(_I[f],open(p,'wb'))
    return _I[f]
ATTR=re.compile(r'\b(static|extern|SLJIT_API_FUNC_ATTRIBUTE|SLJIT_FUNC_ATTRIBUTE|SLJIT_INLINE|SLJIT_NOINLINE|PCRE_EXP_DEFN|PCRE_EXP_DECL|PCRE_CALL_CONVENTION|SLJIT_CALL_ATTRIBUTE)\b[ \t]*')
def head(cl):
    h=ATTR.sub('',cl.split('{',1)[0]); h=re.sub(r'\s+',' ',h).strip().rstrip(';').strip(); return h
def est(va,kind='functions'):
    e=REG[kind].get('0x%016X'%va); return e and e['name']
def credit(files,name):
    L=['// %s from the published source of PCRE 8.41 (%s).'%(name,', '.join(files)),'// It is PCRE\'s own code, cut down to the declarations this function needs, and not a reconstruction.']
    C=[]
    for f in files:
        s=open(S.R+'/'+f,errors='replace').read()[:4000]
        if f.startswith('sljit/'): q=['Stack-less Just-In-Time compiler. Copyright Zoltan Herczeg (hzmester@freemail.hu). All rights reserved.']
        else:
            q=['Written by Philip Hazel. %s. All rights reserved.'%re.search(r'Copyright \(c\) 1997-\d+ University of Cambridge',s)[0]]
            if f=='pcre_jit_compile.c': q.append('The machine code generator part (this module) was written by Zoltan Herczeg. Copyright (c) 2010-2013.')
        for x in q:
            if x not in C: C.append(x)
    L+=['// '+x for x in C]
    L.append('// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.')
    return L
def tidy(t): return re.sub(r'\n[ \t]*\n+','\n',re.sub(r'[ \t]+\n','\n',t+'\n')).strip('\n')
def gen(name,inline=(),bodies=(),outl=(),xf=(),nat=False,noal=False,edit=None,note=None,pre='',modes=None):
    X_=[]
    if modes is not None: bodies=[n for n,m in modes.items() if m in 'bn']; inline=list(inline)+[n for n,m in modes.items() if m=='f']; isn={n for n,m in modes.items() if m=='n'}
    else: isn=set(bodies) if nat else set()
    va,f=FN[name],(MAP[name][1] if name in MAP else {'jit_machine_stack_exec':'pcre_jit_compile','get_class_iterator_size':'pcre_jit_compile','_pcre_ord2utf':'pcre_ord2utf8'}[name]); I=load(f)
    I=list(I); have={n for x in I for n in x[1]}
    defined={n for x in I if x[0]=='C' and x[7] is True for n in x[1]}
    # definitions from the library's other files that the link inlined or folded here
    for n in list(xf)+['_pcre_OP_lengths']:
        J=load(XF[n]); q=[x for x in J if n in x[1] and x[0]=='C' and (x[7] is True or '=' in x[3])]
        if not q or n in defined: continue
        x=list(q[0]); x[3]='static '+x[3].lstrip() if '=' in x[3] and not S.is_func(x[3]) else x[3]
        for v in x[1]:
            for y in J:
                if v in y[1] and y is not q[0] and y[7] is not True and n not in ('pcre_fullinfo',) and n not in have: I.append(y)
        W=sorted(x[6]); add=[]
        while W:
            m=W.pop(0)
            if m not in have:
                have.add(m)
                for y in J:
                    if m in y[1]: add.append(y); W+=sorted(y[6])
        add=[y for y in J if any(y is z for z in add)]
        hasfn=[k for k,z in enumerate(I) if z[0]=='C' and z[7] is True and S.is_func(z[3])][0]; I[hasfn:hasfn]=add
        I=[z for z in I if not (n in z[1] and z[0]=='C')]
        ff=[k for k,z in enumerate(I) if z[0]=='C' and z[7] is True and S.is_func(z[3])][0]; I.insert(ff,tuple(x))
    by={}
    for k,x in enumerate(I):
        for n in x[1]: by.setdefault(n,[]).append(k)
    fold=set(); use=set(); out={}; data={}; Q=[name]; seen=set(); inc=set(); inl=[]
    direct=set()
    if bodies and bodies[0]=='*':
        t0,o0,i0=gen(name,inline,(),outl,xf,nat,noal,edit); bodies=[n for n in o0 if n in FN and n not in bodies[1:] and n!=name]
    elif bodies and bodies[0]=='**':
        z=bodies[1:]; done=set()
        while 1:
            t0,o0,i0=gen(name,inline,sorted(done),outl,xf,nat,noal,edit); new={n for n in o0 if n in FN and n not in z and n!=name}-done
            if not new: break
            done|=new
        bodies=sorted(done)
    while Q:
        n=Q.pop()
        if n in seen: continue
        seen.add(n)
        for h,l in HDR.items():
            if n in l: inc.add(h)
        ks=by.get(n,[])
        isf=[k for k in ks if I[k][0]=='C' and I[k][7] is True and S.is_func(I[k][3])]
        pro=[k for k in ks if I[k][0]=='C' and k not in isf and re.search(r'\b%s\s*\(|PRIV\s*\(\s*%s\s*\)\s*\('%(n,n[6:]),I[k][3]) and not I[k][3].strip().startswith(('typedef','struct','enum'))]
        for k in ks:
            if k in isf or k in pro: continue
            x=I[k]
            if x[0]=='C' and not x[3].strip().startswith(('typedef','struct','enum','union')) or x[0]=='C' and re.match(r'\s*struct\s+\w+\s*\*?\s*\w+\s*[;=]',x[3]) :
                # a variable
                if n in('pcre_malloc','pcre_free'): fold.add(n); seen.add(n[5:]); continue
                if '=' in x[3] and 'const' in x[3] and not n in EXTRA: use.add(k); Q+=x[6]
                elif n in SY or n in EXTRA: data[n]=k; Q+=x[6]
                elif 'extern' not in x[3]: use.add(k); Q+=x[6]
                else: data[n]=k; Q+=x[6]
                continue
            if n in('pcre_malloc','pcre_free'): fold.add(n); continue
            use.add(k); Q+=x[6]
        if isf or pro:
            if n==name or (isf and (n not in FN or n in inline or n in xf or n in bodies) and n not in outl):
                use.add(isf[0]); Q+=I[isf[0]][6]
                if n!=name: inl.append(n)
                if pro and n!=name: use.add(pro[0])
            else:
                out[n]=(isf or pro)[0]; Q+=[r for r in I[out[n]][6] if re.search(r'\b%s\b'%re.escape(r),I[out[n]][3].split('{',1)[0])]
    P=[]; T=[]; files=[]
    for k,x in enumerate(I):
        if k not in use: continue
        if x[0]=='I': continue
        isfn=x[0]=='C' and x[7] is True and S.is_func(x[3])
        if x[0]=='U' and len([1 for z in by[x[1][0]] if I[z][0]=='D'])<2: continue
        if isfn:
            n=x[1][0]; t=x[2].strip('\n')
            if x[4] not in files: files.append(x[4])
            # signature on one line, attributes out
            c=x[3]; hd=head(c); hd=re.sub(r'\bPRIV\s*\(\s*(\w+)\s*\)',r'_pcre_\1',hd); rawb=x[2]
            i=S.strip_comments_pos(rawb)
            body=rawb[i:]
            if n==name:
                t='// 0x%016X\n%s\n%s'%(va,hd,body)
            elif n in bodies: t='// 0x%016X\nstatic %s%s\n%s'%(FN[n],'' if nat or n in isn else '__declspec(noinline) ',hd,body)
            else:
                fi='SLJIT_INLINE' in c or n in inline
                t='static %s%s\n%s'%('__forceinline ' if fi else '',hd,body)
            T.append(t)
        elif x[0]=='C' and x[1] and x[1][0] in inl: T.append('static '+head(x[3])+';')
        else: (T if T and x[0] in 'DU' and len(by[x[1][0]])>1 else P).append(tidy(x[3]) if x[0]=='C' else re.sub(r'^\s*#\s*(define|undef)\s+',r'#\1 ',tidy(x[3])))
    X=[]; mac={}
    if 'malloc' in seen or 'pcre_malloc' in fold:
        inc.discard('<stdlib.h>'); inc.add('<stddef.h>')
        X.append('#define malloc sub_00000001414F7728'); X.append('void* sub_00000001414F7728(size_t nSize);   // 0x00000001414F7728')
        X.append('// iblis: differs the runtime\'s malloc, declared with its real parameter')
    if 'free' in seen or 'pcre_free' in fold: inc.discard('<stdlib.h>'); inc.add('<stddef.h>'); X.append('void free(void* pMemory);   // 0x00000001414E8158'); X.append('// iblis: differs the runtime\'s free, declared with its real parameter')
    if fold: X.append('// The library calls these through pointers that the game never changes; the link folded them into the runtime\'s functions.')
    for n in sorted(fold): X.append('#define %s %s'%(n,n[5:]))
    for n,k in sorted(data.items(),key=lambda z:SY.get(z[0],EXTRA.get(z[0],0))):
        a=SY.get(n) or EXTRA.get(n); d=re.sub(r'\s+',' ',I[k][3].split('=')[0]).strip().rstrip(';'); d=re.sub(r'\bPRIV\s*\(\s*(\w+)\s*\)',r'_pcre_\1',d); d=ATTR.sub('',d)
        # one declarator only
        if n in SIZES: d=re.sub(r'\[\s*\]','[%d]'%SIZES[n],d)
        if a:
            e=est(a,'data')
            if e and e!=n: X.append('#define %s %s'%(n,e)); d=re.sub(r'\b%s\b'%n,e,d)
        m=re.match(r'(.*?)\(\s*\*\s*(\w+)\s*\)\s*(\(.*\))$',d.strip())   # a marker needs a plain declarator: name the function or row type first
        if m: X.append('typedef %s%s_t%s;'%(m[1],m[2],m[3])); d='%s_t *%s'%(m[2],m[2])
        m=re.match(r'(const )?(\w+) (\w+)(\[[^\]]*\])(\[[^\]]*\])$',d.strip())
        if m: X.append('typedef %s %s_row%s;'%(m[2],m[3],m[5])); d='%s%s_row %s%s'%(m[1] or '',m[3],m[3],m[4])
        X.append('extern %s;   %s'%(d.strip(),'// 0x%016X'%a if a else '// UNKNOWN '+n))
        if a and est(a,'data'): X.append("// iblis: differs this is PCRE's own type; the record names it its own way")
    for n,k in sorted(out.items(),key=lambda z:FN[z[0]] if z[0] in FN else 0):
        h=head(I[k][3]); h=re.sub(r'\bPRIV\s*\(\s*(\w+)\s*\)',r'_pcre_\1',h); a=FN.get(n)
        e=est(a) if a else None
        if e and e!=n: X.append('#define %s %s'%(n,e)); h=re.sub(r'\b%s\b(?=\s*\()'%n,e,h,count=1)
        if n in DROP:
            keep=DROP[n]; m=re.match(r'(.*?)(\w+)\((.*)\)$',h); ps=[x.strip() for x in m[3].split(',')]; an=[re.search(r'(\w+)$',x)[1] for x in ps]
            X=[x for x in X if not x.startswith('#define %s '%n)]
            X.append('// The link dropped the %s argument, which the function never reads.'%', '.join(an[i] for i in range(len(ps)) if i not in keep))
            h='%s%s(%s)'%(m[1],e or m[2],', '.join(ps[i] for i in keep)); mac[n]='#define %s(%s) %s(%s)'%(n,', '.join(an),e or m[2],', '.join(an[i] for i in keep))
            X.append(mac[n])
        X.append('%s%s;   %s'%('__declspec(noalias) ' if noal else '',h,'// 0x%016X'%a if a else '// UNKNOWN '+n))
        if e and e!=n or REG['functions'].get('0x%016X'%(a or 0)): X.append('// iblis: differs this is PCRE\'s own prototype; the record names the types its own way')
    # a function used before its definition gets a prototype
    TN=[(k,re.search(r'^((?:static )?(?:__forceinline |__declspec\(noinline\) )?)([^\n]*?\b(\w+)\([^\n]*\))\n\{',z,re.M)) for k,z in enumerate(T)]
    for k,m in TN:
        if m and any(q<k and re.search(r'\b%s\s*\('%m[3],T[q].split('{',1)[1] if '{' in T[q] else '') for q,_ in TN) and not any(re.match(r'static [^{]*\b%s\([^{]*;$'%m[3],z) for z in T): X.append('%s%s;'%(m[1].replace('__forceinline ',''),m[2]))
    t='\n'.join(credit([z if z.startswith('sljit') else z for z in files],name))+'\n// iblis: lang:c\n\n'+''.join('#include %s\n'%h for h in sorted(inc))+'\n'+pre+'\n'.join(P)+'\n\n'+'\n'.join(X)+'\n\n'+'\n\n'.join(T)+'\n'
    # match.py refuses the text '_emit' (inline assembly's keyword): call those functions by their recorded names
    L=[]; t=t.replace('check_sljit_emit_','check_sljit_')
    for n in sorted(set(re.findall(r'(?<!check_)\bsljit_emit\w*',t)),key=len,reverse=True):
        a=FN.get(n); e=(est(a) if a else None) or ('sub_%016X'%a if a and n!=name else None)
        if a and n in out or a and n==name:
            e=e or 'sub_%016X'%a; t=re.sub(r'#define %s \S+\n'%n,'',t); w=n[6:] if n in DROP else e; t=re.sub(r'\b%s\b'%n,w,t); L.append('// %s is sljit\'s %s.'%(e,n[6:]))
        else: t=re.sub(r'\b%s\b'%n,n[6:],t)
    if L: t=t.replace('// iblis: lang:c\n','\n'.join(sorted(L))+'\n// iblis: lang:c\n',1)
    if edit: t=edit(t)
    return t,out,inl
if __name__=='__main__':
    n=sys.argv[1]; kw={}
    for a in sys.argv[2:]:
        k,v=a.split('=',1); kw[k]=v.split(',')
    t,o,i=gen(n,**kw); va='%X'%FN[n]; d='/home/claude/iblis-2r/work/'+va; os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(t)
    print(n,va,len(t),'calls',list(o),'inlined',i)
