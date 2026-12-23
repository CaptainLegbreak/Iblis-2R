# mk(va, {member name: settings expression}, parts, opts): a candidate with hand-written settings expressions
import sys; _a=sys.argv; sys.argv=['x']
import auto,sw,join,re,mass,rgen,protos,itertools
N='''        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
'''
Z=lambda x:'        const __m128i tNone%s = {};\n        _mm_storeu_si128((__m128i*)&%s, tNone%s);\n'%(x,'tHandler'+x if x!='58' else 'szCaption',x)
CT=dict(
 nat='    Settings() : nFlags(0)\n    {\n'+N+'        p48 = 0;\n        n50 = 0;\n        szCaption = 0;\n        p60 = 0;\n    }\n',
 cap=rgen.SC['cap'],
 cap2='    explicit Settings(const char* szCaptionIn) : nFlags(0)\n    {\n'+Z('08')+'        p48 = 0;\n'+Z('18')+'        n50 = 0;\n'+Z('28')+Z('38')+'        p60 = 0;\n        szCaption = szCaptionIn;\n    }\n',
 on=rgen.SC['on'], cpy=join.SCX['cpy'], cpyk=join.SCX['cpyk'], cpy38=join.SCX['cpy38'], copy=join.CP.rstrip('\n')+'\n',
 kind='    explicit Settings(int n)\n    {\n'+Z('08')+'        p48 = 0;\n'+Z('18')+'        n50 = n;\n'+Z('28')+'        nFlags = 8;\n'+Z('38')+Z('58')+'    }\n',
 cpyin=join.SCX['cpy'].replace('const Settings& tOther, void* pfnCall, void* pObject','const Settings& tOther, void* pfnCall').replace('Set(pObject, pfnCall)','Set(sub_00000001403264A0(0), pfnCall)').replace('// The settings of a handler, copied and then joined with others.','// The settings of a handler, joined with others.'),
)
WITH='''    // These settings joined with others, as a new object.
    Settings With(const Settings& tOther) const
    {
        Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
'''
SWT=sw.BOOL.replace('struct SwitchSettings','struct alignas(16) SwitchSettings').replace('    bool b68;                           // 0x68\n    bool b69;                           // 0x69\n    bool b6A;                           // 0x6A\n','    bool aFlags[8];                     // 0x68\n').replace('b6A(b6AIn)\n    {','tEntries()\n    {\n        aFlags[2] = b6AIn;')
HND='''struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
%s    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
};

'''
HC='    Handler() {}\n    Handler(const Handler& tOther) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }\n'
def mk(va,M,ks,fns=(),opt=(),cxx=1,sws=0,w=0,extra=''):
    auto.OPT[:]=list(opt); s,_=auto.gen(va,w)
    i=s.index('// Registers the class'); bd=s[i:]
    c=[x for x in ('void* sub_00000001403264A0(void* pValue);','struct Handler\n') if x in s]; hd=s[:min(s.index(x) for x in c)] if c else s[:i]
    if 'template <class T>\nstruct Holder' in s and 'struct Holder' not in hd: hd+='template <class T>\nstruct Holder\n{\n    T v;\n};\n\n'
    if '_mm' not in hd and '#include <emmintrin.h>' not in hd: hd=rgen.INC+hd
    if sws: hd=hd.replace('// The allocation hook when',sw.FREE+'// The allocation hook when',1)
    fd='';st=set()
    for f in fns:
        pr_=protos.proto(f) or ''
        for l in (((pr_ if '::' not in pr_ else '') or 'void sub_%016X()'%f)+';   // 0x%016X'%f).split('\n'):
            if l.startswith('struct '):
                if l in st: continue
                st.add(l)
            fd+=l+'\n'
    ST=join.ST%''.join(CT[k]+'\n' for k in ks)
    ST=ST[:ST.index('    // These settings joined')]+(WITH if 'copy' in ks else '')+'};\n\n'
    mid=rgen.V3264+fd+HND%(HC if 'copy' in ks else '')+ST+extra+(sw.LIST+SWT if sws else '')
    if sws: mid+='struct Settings_140F07D70;\nvoid sub_0000000140F07D70(Settings_140F07D70* pThis, Settings_140F07D70* pOther);   // 0x0000000140F07D70\n\n'
    out=[]
    L=bd.split('\n')
    for l in L:
        if 'pNone' in l or '// call' in l or 'Apply(' in l or '// settings' in l: continue
        out.append(l)
        m=re.match(r'    (?:MemberInfo\* )?pLast = pLast->(?:Add<|sub_).*\("([^"]*)",|    MemberInfo\* pLast = AddFirst.*, "([^"]*)",',l)
        if m:
            q=M.get(m.group(1) or m.group(2))
            for x in ([q] if isinstance(q,str) else q or []):
                if x.startswith('SW '): out.append('    sub_0000000140F07D70((Settings_140F07D70*)((char*)pLast + 0x40), (Settings_140F07D70*)&%s);'%x[3:])
                elif x.startswith('RAW '): out.append('    '+x[4:])
                else: out.append('    pLast = pLast->Apply(%s);'%x)
    s=('// iblis: std:c++17\n' if cxx else '')+hd+mid+'\n'.join(out)
    return s
def fn(a): return '(void*)sub_%016X'%a
def test(va,L,show=1,save='h'):
    O=mass.orig(va); C=mass.code(va,[s for _,s in L],per=1); R=sorted(((mass.diff(O,c),str(n),i) for i,(c,(n,_)) in enumerate(zip(C,L))),key=lambda x:x[0])
    for r in R[:8]: print(r[:2])
    k=R[0][2]; open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%X/%s.cpp'%(va,save),'w').write(L[k][1]); print(mass.sdiff(O,C[k])[:show])
sys.argv=_a
def chain(s,extra_scope=0):
    # turns the pLast statements into one fluent expression
    i=s.rindex('\nClassInfo* sub_'); b=s[i:]
    L=re.findall(r'\n    (?:MemberInfo\* )?(pLast = .*;)',b); a=b.index('\n    MemberInfo* pLast'); z=b.rindex(L[-1])+len(L[-1])
    e=L[0][8:-1]
    for x in L[1:]: assert x.startswith('pLast = pLast->'),x; e+='\n        '+x[len('pLast = pLast'):-1]
    s=s[:i]+b[:a]+'\n    '+e+';'+b[z:]
    return s
APS='''    // Joins the settings of an on/off member with this one's.
    MemberInfo* Apply(const struct SwitchSettings& tSettings)
    {
        sub_0000000140F07D70((struct Settings_140F07D70*)((char*)this + 0x40), (struct Settings_140F07D70*)&tSettings);
        return this;
    }

'''
def aps(s):
    d='struct Settings_140F07D70;\nvoid sub_0000000140F07D70(Settings_140F07D70* pThis, Settings_140F07D70* pOther);   // 0x0000000140F07D70\n\n'
    s=s.replace(d,'',1); s=s.replace('// Copies every field',d+'// Copies every field',1)
    return s.replace('    template <class T>\n    __forceinline MemberInfo* Add(',APS+'    template <class T>\n    __forceinline MemberInfo* Add(',1)
_z='        p48 = 0;\n        n50 = 0;\n        szCaption = 0;\n        p60 = 0;\n'
CT.update(
 ncap='    explicit Settings(const char* szCaptionIn) : nFlags(0)\n    {\n'+N+_z.replace('szCaption = 0','szCaption = szCaptionIn')+'    }\n',
 non='    // Tells pfnCall of the changes; the object it is called on is none.\n    explicit Settings(void* pfnCall) : nFlags(0)\n    {\n'+N+_z+'        tHandler08.Set(sub_00000001403264A0(0), pfnCall);\n    }\n',
 nkind='    explicit Settings(int n) : nFlags(8)\n    {\n'+N+_z.replace('n50 = 0','n50 = n')+'    }\n')
FRO='''// The same with the settings of the member's own type on the right.
inline SwitchSettings Settings::With(const SwitchSettings& tOther) const
{
    return tOther.With(*this);
}

'''
def fro(s):
    s=s.replace('    // These settings joined with others, as a new object.\n    Settings With(','    struct SwitchSettings With(const struct SwitchSettings& tOther) const;\n    // These settings joined with others, as a new object.\n    Settings With(',1)
    return s.replace('// Registers the class with',FRO+'// Registers the class with',1)
NK=['nat','ncap','non','nkind','copy']
def NUM(T='float',extra=''): return '''// The settings of a number member: its smallest and largest value and the step an editor changes it by.
struct alignas(16) NumberSettings : Settings
{
    %(T)s aLimits[3];                   // 0x68
    EntryArray tEntries;                // 0x78

    NumberSettings(int nWhich, %(T)s tValue) : tEntries()
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
        p60 = &tEntries;
    }
    NumberSettings(const NumberSettings& tOther);   // 0x0000000140F075D0

    // These settings joined with others, as a new object.
    NumberSettings With(const Settings& tOther) const
    {
        NumberSettings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
    NumberSettings With(const NumberSettings& tOther) const
    {
        NumberSettings tResult(*this);
        sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tOther);
        return tResult;
    }
};

'''%dict(T=T)
def constf(va,off):
    # the float a rip-relative instruction at va+off loads
    import struct,capstone
    d=mass._d; pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]
    def at(r):
        for i in range(ns):
            vs,a,rs,rp=struct.unpack_from('<IIII',d,pe+24+op+40*i+8)
            if a<=r<a+vs: return rp+r-a
    o=at(va+off-0x140000000); x=next(capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(d[o:o+16],va+off)); m=re.search(r'rip ([+-]) (0x[0-9a-f]+)',x.op_str)
    t=va+off+x.size+(1 if m[1]=='+' else -1)*int(m[2],16); return struct.unpack_from('<f',d,at(t-0x140000000))[0],hex(t)
APN='''    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct NumberSettings& tSettings)
    {
        sub_0000000140F07AF0((struct Settings_140F07AF0*)((char*)this + 0x40), (struct Settings_140F07AF0*)&tSettings);
        return this;
    }

'''
def num(s,T='float'):
    d='struct Settings_140F07AF0;\nvoid sub_0000000140F07AF0(Settings_140F07AF0* pThis, Settings_140F07AF0* pOther);   // 0x0000000140F07AF0\n\n'
    s=s.replace('// One reflected member.',d+'// One reflected member.',1)
    s=s.replace('// Registers the class with',(sw.LIST if 'struct EntryArray\n{' not in s else '')+NUM(T)+'// Registers the class with',1)
    if sw.FREE not in s: s=s.replace('// The allocation hook when',sw.FREE+'// The allocation hook when',1)
    if 'struct Settings_1407EED70' not in s:
        for a in (WITH,re.search(r'    NumberSettings With\(const Settings& tOther\) const\n.*?\n    \}\n',s,re.S).group(0)): s=s.replace(a,'',1)
    return s.replace('    template <class T>\n    __forceinline MemberInfo* Add(',APN+'    template <class T>\n    __forceinline MemberInfo* Add(',1)
CT['nat']+=CT['nat'].replace('    Settings() :','\n    explicit Settings(struct EntryArray* pEntries) :').replace('p60 = 0;','p60 = pEntries;')
SWT=SWT.replace(': tEntries()',': Settings(&tEntries)').replace('        p60 = &tEntries;\n','').replace('    bool aFlags[8];   ','    bool aFlags[3];   ')
_N=NUM
def NUM(T='float',extra=''): return _N(T).replace(': tEntries()',': Settings(&tEntries)').replace('        p60 = &tEntries;\n','')
