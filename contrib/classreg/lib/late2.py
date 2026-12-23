# more of the parts that a long chain calls out of line, and settings of two numbers: extra(t) adds what the body of t uses
import re
REG='// Registers the class with'
PAIR="""// A member function that is called when a value changes: its address and what is added to the object it is called on.
struct Method
{
    void* pfnCall;                      // 0x00
    int nAdjust;                        // 0x08
    int nUnk0C;
    Method(void* pfnCallIn) : pfnCall(pfnCallIn), nAdjust(0) {}
};

"""
def hnd(n,a,doc): return """// The settings that hold %s, built out of line.
// 0x0000000%s
static __declspec(noinline) Settings sub_0000000%s(Method tMethod)
{
    return Settings(HANDLER%s, tMethod);
}

"""%(doc,a,a,n)
N='''        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
'''
SWL='''// The settings of an on/off member with its first value, built out of line.
// 0x0000000140F6BD30
static __declspec(noinline) SwitchSettings sub_0000000140F6BD30(const bool& bValue)
{
    return SwitchSettings(LATE, bValue);
}

'''
SWJ='''// The settings of an on/off member joined with settings that any member has, as a new object.
// 0x0000000140F07260
static __declspec(noinline) SwitchSettings operator<<(const SwitchSettings& tFirst, const Settings& tSecond)
{
    SwitchSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

'''
V2='''// Two numbers of one value.
struct Vec2
{
    int a[2];

    Vec2() {}
    explicit Vec2(int x) { a[0] = x; a[1] = x; }
};
struct Settings_140F97A70;
void sub_0000000140F97A70(Settings_140F97A70* pThis, Settings_140F97A70* pOther);   // 0x0000000140F97A70
struct Entries2
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// The settings of a member of two numbers.
struct Vec2Settings : Settings
{
    Vec2 aLimits[3];                    // 0x68
    Entries2 tEntries;                  // 0x80

    Vec2Settings();   // 0x0000000140F5D350
    Vec2Settings(int nWhich, const Vec2& tValue) : Vec2Settings()
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    Vec2Settings(const Vec2Settings& tOther);   // 0x0000000140F97910
    ~Vec2Settings();   // 0x0000000140F5D010
    // These settings joined with others, as a new object.
    Vec2Settings With(const Settings& tOther) const
    {
        Vec2Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
    Vec2Settings With(const Vec2Settings& tOther) const
    {
        Vec2Settings tResult(*this);
        sub_0000000140F97A70((Settings_140F97A70*)&tResult, (Settings_140F97A70*)&tOther);
        return tResult;
    }
};

inline MemberInfo* MemberInfo::Apply(const Vec2Settings& tSettings)
{
    sub_0000000140F97A70((Settings_140F97A70*)((char*)this + 0x40), (Settings_140F97A70*)&tSettings);
    return this;
}

'''
V4W='''    Vec4Settings With(const Vec4Settings& tOther) const
    {
        Vec4Settings tResult(*this);
        sub_0000000140F803B0((Settings_140F803B0*)&tResult, (Settings_140F803B0*)&tOther);
        return tResult;
    }
'''
ADD='    template <class T>\n    __forceinline MemberInfo* Add('
def calls(t): 
    import collections
    return collections.Counter(re.findall(r'\bcall 0x(\w+)',t))
def extra(t,C):
    i=t.index(REG); h,b=t[:i],t[i:]
    if 'Vec2Settings(' in b:
        h=h.replace(ADD,"    // Joins the settings of a member of two numbers with this one's.\n    MemberInfo* Apply(const struct Vec2Settings& tSettings);\n"+ADD,1)+V2
    if 'Vec4Settings(' in b:
        h=h.replace('    Vec4Settings(const Vec4Settings& tOther);   // 0x0000000140F801A0\n','    Vec4Settings(const Vec4Settings& tOther);   // 0x0000000140F801A0\n'+('    ~Vec4Settings();   // 0x0000000140F5CFC0\n' if C['140f5cfc0'] else '')+(V4W if re.search(r'With\(Vec4Settings',b) else ''),1)
        if C['140f5cfc0']: h=re.sub(r'(struct Entries4\n\{\n.*?)\n    __forceinline ~Entries4\(\)\n.*?\n    \}\n\};\n',r'\1};\n',h,flags=re.S)
    for n,a,doc in (('38','140F5C310','the handler at +0x38'),('08','140F5C290','the handler at +0x08')):
        if 'LateHandler%s('%n in b:
            if 'struct Method' not in h:
                h=h.replace("// What a member's editor shows and does",PAIR+"// What a member's editor shows and does",1)
            if 'enum Handler%sTag'%n not in h:
                h=h.replace(PAIR,PAIR+'enum Handler%sTag { HANDLER%s };\n\n'%(n,n),1)
                k='    // Tells pfnCall of the changes'; assert k in h
                h=h.replace(k,'''    Settings(Handler%sTag, const Method& tMethodIn) : nFlags(0)
    {
%s        tHandler%s.Set(tMethodIn);
    }

'''%(n,N,n)+k,1)
            if 'inline void Handler::Set(const Method' not in h: h=h.replace('    void Set(void* p, void* pfn) {','    void Set(const struct Method& tMethodIn);\n    void Set(void* p, void* pfn) {',1).replace(PAIR,PAIR+'''inline void Handler::Set(const Method& tMethodIn)
{
    Method tMethod = tMethodIn;
    void* pResult = sub_00000001403264A0((void*)(long long)tMethod.nAdjust);
    Method tAgain = tMethodIn;
    pObject = pResult;
    pfnCall = tAgain.pfnCall;
}

''',1)
            h+=hnd(n,a,doc); b=re.sub(r'LateHandler%s\((sub_\w+)\)'%n,r'sub_0000000%s((void*)\1)'%a,b)
    if 'LateSwitch(' in b:
        k='    SwitchSettings(const SwitchSettings& tOther);   // 0x0000000140F07850\n'; assert k in h
        h=h.replace(k,k+'''    // The same as the first constructor, with the fields cleared in the order of the out-of-line function.
    SwitchSettings(Late, const bool& bValue) : Settings(LATE, &tEntries)
    {
'''+N.replace('        p60 = 0;\n','')+'''        aFlags[2] = bValue;
        nFlags = 4;
    }
''',1)
        h+=SWL; b=b.replace('LateSwitch(','sub_0000000140F6BD30(')
        h=h.replace(ADD,'    MemberInfo* sub_0000000140F07290(const struct SwitchSettings& tSettings);   // 0x0000000140F07290\n'+ADD,1)
        b=re.sub(r'sub_0000000140F07240\((sub_0000000140F6BD30\()',r'sub_0000000140F07290(\1',b)
    if C['140f07260']: h+=SWJ
    if C['140f028e0']:
        k='    SwitchSettings(const SwitchSettings& tOther);   // 0x0000000140F07850\n'
        if k in h: h=h.replace(k,k+'    ~SwitchSettings();   // 0x0000000140F028E0\n',1)
    return h+b
