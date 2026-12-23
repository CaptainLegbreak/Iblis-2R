# nat(t): the source of a class registration in its natural form. Every settings function is an ordinary inline function and the whole registration one
# expression, as in the original; the compiler itself then stops inlining at the original's place, and keeps the temporaries apart.
import re
REG='// Registers the class with'
METHOD='''// A member function of the class, called when a value changes: its address and what is added to the object it is called on.
struct Method
{
    void* pfnCall;                      // 0x00
    int nAdjust;                        // 0x08
    int nUnk0C;
};

'''
SETTINGS='''void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

%s// A call to make: the object and the function.
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08

    Handler() : pObject(0), pfnCall(0) {}
    Handler(const Handler& tOther) : pObject(0), pfnCall(0)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
    }
    // Calls the member function on the object itself: nothing but the adjustment is known yet.
    void Set(Method tMethod)
    {
        void* pResult = sub_00000001403264A0((void*)(long long)tMethod.nAdjust);
        Method tAgain = tMethod;
        pObject = pResult;
        pfnCall = tAgain.pfnCall;
    }
};

// What a member's editor shows and does: flags, four handlers, a kind and a caption.
struct Settings
{
    unsigned int nFlags;                // 0x00
    Handler tHandler08;                 // 0x08
    Handler tHandler18;                 // 0x18
    Handler tHandler28;                 // 0x28
    Handler tHandler38;                 // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    const char* szCaption;              // 0x58
    void* pEntries;                     // 0x60

    Settings(void* pEntriesIn = 0) : nFlags(0), p48(0), n50(0), szCaption(0), pEntries(pEntriesIn) {}
};

'''%METHOD
FN={
'Caption':('0x0000000140F6BC30','The settings that hold a caption.','Settings','const char* szCaption','    tSettings.szCaption = szCaption;\n'),
'Kind':('0x0000000140F6BC70','The settings that hold a kind.','Settings','int nKind','    tSettings.n50 = nKind;\n    tSettings.nFlags = 8;\n'),
'Hidden':('0x0000000140F6BCB0','The settings that hold only the flag 16.','Settings','','    tSettings.nFlags = 16;\n'),
'OnValue08':('0x0000000140F5C290','The settings that hold the handler at +0x08.','Settings','Method tMethod','    tSettings.tHandler08.Set(tMethod);\n'),
'OnValue38':('0x0000000140F5C310','The settings that hold the handler at +0x38.','Settings','Method tMethod','    tSettings.tHandler38.Set(tMethod);\n'),
'StartValue':('0x0000000140F6BE30','The settings of a number member that starts with a value.','NumberSettings','const float& tValue','    tSettings.aLimits[2] = tValue;\n    tSettings.nFlags = 4;\n'),
'LowestValue':('0x0000000140F6BE80','The settings of a number member with a smallest value.','NumberSettings','const float& tValue','    tSettings.aLimits[0] = tValue;\n    tSettings.nFlags = 1;\n'),
'StartInt':(None,'The settings of a whole number member that starts with a value.','IntSettings','const int& nValue','    tSettings.aLimits[2] = nValue;\n    tSettings.nFlags = 4;\n'),
'LowestInt':(None,'The settings of a whole number member with a smallest value.','IntSettings','const int& nValue','    tSettings.aLimits[0] = nValue;\n    tSettings.nFlags = 1;\n'),
'StartSwitch':('0x0000000140F6BD30','The settings of an on/off member with its first value.','SwitchSettings','const bool& bValue','    tSettings.aFlags[2] = bValue;\n    tSettings.nFlags = 4;\n'),
'StartVec2':(None,'The settings of a member of two numbers that starts with a value.','Vec2Settings','const Vec2& tValue','    tSettings.aLimits[2] = tValue;\n    tSettings.nFlags = 4;\n'),
'LowestVec2':(None,'The settings of a member of two numbers with a smallest value.','Vec2Settings','const Vec2& tValue','    tSettings.aLimits[0] = tValue;\n    tSettings.nFlags = 1;\n'),
'StartVec4':(None,'The settings of a member of four numbers that starts with a value.','Vec4Settings','const Vec4& tValue','    tSettings.aLimits[2] = tValue;\n    tSettings.nFlags = 4;\n'),
'LowestVec4':(None,'The settings of a member of four numbers with a smallest value.','Vec4Settings','const Vec4& tValue','    tSettings.aLimits[0] = tValue;\n    tSettings.nFlags = 1;\n'),
}
def fn(k):
    a,d,T,p,b=FN[k]
    return '// %s\n%sinline %s %s(%s)\n{\n    %s tSettings;\n%s    return tSettings;\n}\n\n'%(d,'// %s\n'%a if a else '',T,k,p,T,b)
ENTRY='''// Values paired with the names an editor shows for them.
struct Entry
{
    void* aValues[2];                   // 0x00
};
struct EntryArray
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
};

'''
# name: (value type, first member after the base, copy, join, apply, with-any, with-same, destructor, comment, own constructor)
KIND={
'SwitchSettings':('bool aFlags[3];                     // 0x68','// 0x70','0x0000000140F07850','140F07D70','0x0000000140F07290','0x0000000140F07260',None,'0x0000000140F028E0','The settings of an on/off member: its values and their names.',None,'EntryArray'),
'NumberSettings':('float aLimits[3];                   // 0x68','// 0x78','0x0000000140F075D0','140F07AF0','0x0000000140F07240','0x0000000140F07210','0x0000000140F072B0','0x00000001407EA2B0','The settings of a number member: its smallest, largest and first value.',None,'EntryArray'),
'IntSettings':('int aLimits[3];                     // 0x68','// 0x78','0x0000000140F075D0','140F07AF0','0x0000000140F07240','0x0000000140F07210','0x0000000140F072B0','0x00000001407EA2B0','The same for a whole number.',None,'EntryArray'),
'Vec2Settings':('Vec2 aLimits[3];                    // 0x68','// 0x80','0x0000000140F97910','140F97A70',None,None,None,'0x0000000140F5D010','The settings of a member of two numbers.','0x0000000140F5D350','EntryArray'),
'Vec4Settings':('Vec4 aLimits[3];                    // 0x68','// 0x98','0x0000000140F801A0','140F803B0',None,None,None,'0x0000000140F5CFC0','The settings of a member of four numbers.','0x0000000140F5D2B0','EntryArray'),
}
ALIGN=True
VALS={'Vec2Settings':'''// Two numbers of one value.
struct Vec2
{
    int a[2];

    Vec2() {}
    explicit Vec2(int n) { a[0] = n; a[1] = n; }
};

''','Vec4Settings':'''// Four numbers.
struct Vec4
{
    int a[4];

    Vec4() {}
    explicit Vec4(int n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
    Vec4(int x, int y, int z, int w) { a[0] = x; a[1] = y; a[2] = z; a[3] = w; }
};

'''}
def kind(T,b):
    v,eo,cp,jn,ap,wa,ws,dt,doc,own,ea=KIND[T]
    s=VALS.get(T,'')+'// %s\nstruct %s%s : Settings\n{\n    %s\n    EntryArray tEntries;                %s\n\n'%(doc,'alignas(16) ' if ALIGN else '',T,v,eo)
    s+='    %s();   // %s\n'%(T,own) if own else '    %s() : Settings(&tEntries) {}\n'%T
    s+='    %s(const %s& tOther);   // %s\n    ~%s();   // %s\n};\n'%(T,T,cp,T,dt)
    if 'void sub_0000000%s('%jn not in b: s+='struct Settings_%s;\nvoid sub_0000000%s(Settings_%s* pThis, Settings_%s* pOther);   // 0x0000000%s\n'%(jn,jn,jn,jn,jn)
    s+='\n// These settings joined with others that any member has, as a new object.\n%sinline %s operator<<(const %s& tFirst, const Settings& tSecond)\n{\n    %s tResult(tFirst);\n    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);\n    return tResult;\n}\n'%('// %s\n'%wa if wa else '',T,T,T)
    s+='// The same with settings of the same kind.\n%sinline %s operator>>(const %s& tFirst, const %s& tSecond)\n{\n    %s tResult(tFirst);\n    sub_0000000%s((Settings_%s*)&tResult, (Settings_%s*)&tSecond);\n    return tResult;\n}\n'%('// %s\n'%ws if ws else '',T,T,T,T,jn,jn,jn)
    s+='// Joins the settings with the member\'s own.\n%sinline MemberInfo* MemberInfo::Apply(const %s& tSettings)\n{\n    sub_0000000%s((Settings_%s*)((char*)this + 0x40), (Settings_%s*)&tSettings);\n    return this;\n}\n\n'%('// %s\n'%ap if ap else '',T,jn,jn,jn)
    return s
ADDF={'sub_0000000140F07190':('AddNumber','0x0000000140F07190','Member_140F07A50','number'),'sub_0000000140F07110':('AddSwitch','0x0000000140F07110','Member_140F079B0','on/off')}
def expr(b):
    q=r'"(?:[^"\\]|\\.)*"'
    b=re.sub(r'\.With\((?=(?:Number|Int|Switch|Vec\d)Settings\()',' >> (',b); b=b.replace('.With(',' << (')
    b=re.sub(r'(?<![A-Za-z])Settings\((%s)\)'%q,r'Caption(\1)',b); b=b.replace('LateCaption(','Caption(')
    b=re.sub(r'(?<![A-Za-z])Settings\(\(void\*\)(\w+)\)',r'OnValue08(METH(\1))',b); b=re.sub(r'(?<![A-Za-z])Settings\(\(Handler(\w\w)\*\)(\w+)\)',r'OnValue\1(METH(\2))',b)
    b=re.sub(r'(?:LateHandler|sub_0000000140F5C)(?:310|38)\((?:\(void\*\))?(sub_\w+)\)',r'OnValue38(METH(\1))',b); b=re.sub(r'(?:LateHandler|sub_0000000140F5C)(?:290|08)\((?:\(void\*\))?(sub_\w+)\)',r'OnValue08(METH(\1))',b)
    b=re.sub(r'(?<![A-Za-z])Settings\((\d+)\)',r'Kind(\1)',b).replace('LateKind(','Kind(').replace('LateHidden(','Hidden(').replace('Settings(HIDDEN)','Hidden()')
    for T,n in (('Number','Value'),('Int','Int'),('Vec2','Vec2'),('Vec4','Vec4')): b=b.replace(T+'Settings(2, ','Start%s('%n).replace(T+'Settings(0, ','Lowest%s('%n)
    b=b.replace('sub_0000000140F6BE30(','StartValue(').replace('sub_0000000140F6BE80(','LowestValue('); b=re.sub(r'(?:SwitchSettings|LateSwitch|sub_0000000140F6BD30)\(','StartSwitch(',b)
    b=re.sub(r'->sub_0000000140F07(?:240|290)\(','->Apply(',b); b=b.replace('->sub_0000000140F072E0(','->Apply(')
    # parentheses that only held an operand of With
    out='';i=0;st=[]
    while i<len(b):
        c=b[i]
        if c=='"':
            j=i+1
            while b[j]!='"': j+=2 if b[j]=='\\' else 1
            out+=b[i:j+1]; i=j+1; continue
        if c=='(':
            st.append(out.endswith((' >> ',' << ')))
            if not st[-1]: out+=c
        elif c==')':
            if not st.pop(): out+=c
        else: out+=c
        i+=1
    return re.sub(r'METH\((\w+)\)',r'Method{ (void*)\1, 0 }',out)
def nat(t):
    i=t.index(REG); h,b=t[:i],t[i:]
    b=expr(b)
    j=h.index('void* sub_00000001403264A0(void* pValue);') if 'void* sub_00000001403264A0(void* pValue);' in h else h.index('struct Handler\n')
    pre=h[:j]; rest=h[j:]
    cb=''.join(l+'\n' for l in rest.split('\n') if re.match(r'[\w* ]+ sub_\w+\([^)]*\);   // 0x',l) and re.search(r'\b'+re.search(r'sub_\w+',l).group(0)+r'\b',b))
    # the member's own list of functions
    a=pre.index('    // Joins the settings with the member\'s own.'); z=pre.index('    template <class T>\n    __forceinline MemberInfo* Add(',a)
    decl=''.join('    MemberInfo* %s(const char* szName, void* pValue);   // 0x%s\n'%(n,n[4:]) for n in dict.fromkeys(re.findall(r'->(sub_\w+)\("',b)) if n not in ADDF)
    Ts=[T for T in KIND if re.search(r'(?:%s)\('%{'SwitchSettings':'StartSwitch','NumberSettings':'StartValue|LowestValue','IntSettings':'StartInt|LowestInt','Vec2Settings':'Vec2','Vec4Settings':'Vec4'}[T],b)]
    if '->Apply(' in b and re.search(r'->Apply\((?:Caption|Kind|Hidden|OnValue)',b): Ts=['']+Ts
    ap="    // Joins the settings with the member's own.\n"+''.join('    MemberInfo* Apply(const struct %s& tSettings);\n'%(T or 'Settings') for T in Ts)
    cat="    // Names the category that the class's next members are listed under.\n    MemberInfo* Category(const char* szNameIn)\n    {\n        pClass->szCategory = szNameIn;\n        return this;\n    }\n" if '->Category(' in b else ''
    adds=''
    for s,(n,va,T,d) in ADDF.items():
        if s+'(' in b or 'Add<%s>("'%T in b:
            b=b.replace(s+'(',n+'(').replace('Add<%s>("'%T,n+'("'); decl+='    MemberInfo* %s(const char* szName, void* pValue);\n'%n
            adds+='// Adds %s member after this one.\n// %s\ninline MemberInfo* MemberInfo::%s(const char* szName, void* pValue)\n{\n    return Add<%s>(szName, pValue);\n}\n\n'%('an on/off' if d!='number' else 'a number',va,n,T)
    pre=pre[:a]+decl+cat+ap+pre[z:]
    for x in ('140F07AF0','140F07D70'): pre=re.sub(r'struct Settings_%s;\nvoid sub_0000000%s\([^\n]*\n\n?'%(x,x),'',pre)
    pre=pre.replace('__forceinline MemberInfo* Add(','MemberInfo* Add(').replace('template <class T>\n__forceinline MemberInfo* AddFirst(','template <class T>\ninline MemberInfo* AddFirst(')
    s=pre+cb+SETTINGS
    if Ts and Ts[0]=='':
        s+='inline MemberInfo* MemberInfo::Apply(const Settings& tSettings)\n{\n    sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);\n    return this;\n}\n\n'; Ts=Ts[1:]
    if Ts: s+=ENTRY
    for T in Ts: s+=kind(T,s)
    for k in FN:
        if re.search(r'\b%s\('%k,b): s+=fn(k)
    return s+adds+b
