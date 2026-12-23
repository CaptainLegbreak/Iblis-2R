# whole source from the image: b = builder(VA); b(o,w) gives the source that nx()/crv()/run() take
import dec as D
from cr import *
FLOATM={0x140F07190,0x140F07A50,0x140F78AC0}
def plan(va):
    ev=D.dec(va); mem=[]; pend=None
    ev=[('call',)+e[1:]+(('+',) if i+1<len(ev) and ev[i+1][0]=='add' and isinstance(e[4],str) and not(isinstance(e[5],tuple) and e[5][0]=='abs') else ()) if e[0]=='call' else e for i,e in enumerate(ev)]
    for e in ev:
        if e[0]=='call' and e[1]==0x140F072E0: mem[-1]['ap'].append((e[5].replace('\n','\\n'),'call')); continue
        if e[0]=='call': mem.append(dict(fn=e[1],name=e[4] if isinstance(e[4],str) else None,ap=[],add=e[-1]=='+' )); pend=mem[-1] if mem[-1]['add'] else None
        elif e[0]=='add':
            if pend: pend=None
            else: mem.append(dict(fn=None,name=None,ap=[]))
        elif e[0]=='apply': mem[-1]['ap'].append((e[1].replace('\n','\\n'),e[2]))
        elif e[0]=='cat': mem[-1]['cat']=e[1]
        else: mem.append(dict(odd=e,ap=[],fn=None,name=None)) if 0 else print('odd',e)
    return mem
def v3b(m):
    import struct
    return 'Vec3(%s)'%D.fl_(struct.unpack('<f',struct.pack('<I',int(m.group(1))))[0])
def bits(m):
    v=int(m.group(2)); 
    if v<1000000: return m.group(0)
    import struct
    f=struct.unpack('<f',struct.pack('<I',v&0xffffffff))[0]; return '%s%s%s'%(m.group(1),D.fl_(f),m.group(3))
def conv(x,fl):
    if fl:
        x=re.sub(r'(NumberSettings\(\d, )(\d+)(\))',bits,x)
        x=re.sub(r'NumberSettings\((\d), (-?\d+)\)',r'NumberSettings(\1, \2.0f)',x); x=re.sub(r'BETWEEN, (-?\d+)(?=,)',r'BETWEEN, \1.0f',x); x=re.sub(r'(BETWEEN, [^,]*, -?\d+)\)',r'\1.0f)',x); x=re.sub(r'(\d)e\+0?(\d)f',lambda m:m.group(0),x)
        x=re.sub(r'(-?\d+(?:\.\d+)?)e\+(\d+)f',lambda m: ('%.1f'%float(m.group(0)[:-1]))+'f',x)
        return x
    return x.replace('NumberSettings(','IntSettings(')
TY=('SwitchSettings','IntSettings','NumberSettings')
def swapfirst(x):
    m=re.match(r'((?:Int|Number|Switch)Settings\([^()]*\))\.With\((Settings\((?:\(\w+\*\)\w+|"(?:[^"\\]|\\.)*"|\d+)\))\)',x)
    return m.group(2)+'.With('+m.group(1)+')'+x[m.end():] if m else x
def fros(t,types):
    k='    // These settings joined with others, as a new object.\n    Settings With('; assert k in t
    t=t.replace(k,''.join('    struct %s With(const struct %s& tOther) const;\n'%(y,y) for y in types)+k,1)
    return t.replace('// Registers the class with',''.join('// The same with the settings of the member\'s own type on the right.\ninline %s Settings::With(const %s& tOther) const\n{\n    return tOther.With(*this);\n}\n\n'%(y,y) for y in types)+'// Registers the class with',1)
HB=["""    unsigned int nCount = tOther.tEntries.nSize;
    if (nCount)
    {
        unsigned int nTotal = pOwn->tEntries.nSize + nCount;
        if (nTotal > pOwn->tEntries.nCapacity)
            sub_0000000140816520((Array_140816520*)&pOwn->tEntries, nTotal);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);
            pOwn->PushName(tEntry);
        }
    }
""",""]
PN="""
    // Adds a name for one value.
    void PushName(const Entry& tEntry)
    {
        unsigned int nOld = tEntries.nSize;
        int nRoom = 1;
        if (nOld >= tEntries.nCapacity)
            nRoom = Reserve(nOld + 1);
        if (nRoom)
        {
            tEntries.nSize = nOld + 1;
            new (&tEntries.pData[nOld]) Entry(tEntry);
        }
    }
    int Reserve(unsigned int nNeeded)
    {
        unsigned int nNew;
        if (!nNeeded)
            nNew = nNeeded + 8;
        else
        {
            nNew = nNeeded + 8 + (nNeeded >> 1);
            if (nNew < nNeeded)
                return 0;
        }
        return sub_0000000140816520((Array_140816520*)&tEntries, nNew);
    }
"""
NAT='''    // How much room to make for n elements.
    static unsigned int Grown(unsigned int n)
    {
        if (n == 0)
            return n + 8;
        return n + 8 + (n >> 1);
    }
    int PushBack(const Entry& tEntry)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNeeded = nIndex + 1;
            unsigned int nNew = Grown(nNeeded);
            if (nNew < nNeeded)
                return -1;
            if (!sub_0000000140816520((Array_140816520*)this, nNew))
                return -1;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Entry(tEntry);
        return nIndex;
    }
'''
NATJ='''    unsigned int nCount = tOther.tEntries.nSize;
    if (nCount)
    {
        EntryArray& tMine = pOwn->tEntries;
        unsigned int nTotal = tMine.nSize + nCount;
        if (nTotal > tMine.nCapacity)
            sub_0000000140816520((Array_140816520*)&tMine, nTotal);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);
            tMine.PushBack(tEntry);
        }
    }
'''
CL_OLD='''    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    ClassInfo() : szCategory("General"), n10(-1), n1C(0), p20(0), p28(0), p30(0), p38(0) {}
'''
N10='    long long n10;                      // 0x10\n'
PLACES='''    Place tTitle;                       // 0x10  the member shown as the title
    Place tDescription;                 // 0x14  the member shown as the description
'''
PLACE='''// A member's place in the class's list, -1 for none.
struct Place
{
    int nValue;
    Place() : nValue(-1) {}
};

'''
CL_NEW='''    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    MemberList tMembers;                // 0x20
    MemberList tOther;                  // 0x30

    ClassInfo() : szCategory("General"), n1C(0) {}
'''
CL_L='''// An array of pointers to members.
struct MemberList
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    MemberList() : pData(0), nSize(0), nCapacity(0) {}
};

'''
def lists(t):
    # the class holds two arrays with constructors of their own; it settles the class pointer's register
    assert CL_OLD in t
    return t.replace(CL_OLD,CL_NEW,1).replace(N10,PLACES,1).replace('// Describes one reflected class',PLACE+CL_L+'// Describes one reflected class',1)
JOINM='''    // Joins other settings of the same kind with these.
    __forceinline void Join(const IntSettings& tOther)
    {
        unsigned int nCount = tOther.tEntries.nSize;
        if (nCount)
        {
            EntryArray& tMine = tEntries;
            unsigned int nTotal = tMine.nSize + nCount;
            if (nTotal > tMine.nCapacity)
                sub_0000000140816520((Array_140816520*)&tMine, nTotal);
            for (unsigned int i = 0; i < nCount; ++i)
            {
                const Entry& tFrom = tOther.tEntries.pData[i];
                Entry tEntry(tFrom.szName, tFrom.nValue);
                tMine.PushBack(tEntry);
            }
        }
        if (tOther.nFlags & 4)
            aLimits[2] = tOther.aLimits[2];
        if (tOther.nFlags & 1)
            aLimits[0] = tOther.aLimits[0];
        if (tOther.nFlags & 2)
            aLimits[1] = tOther.aLimits[1];
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }

'''
def joinm(t):
    # the join is a method of the settings (0x140F072E0 is equal with it)
    if 'MemberInfo* MemberInfo::ApplyHere(' not in t: return t
    i=t.index('__forceinline MemberInfo* MemberInfo::ApplyHere('); j=t.index('\n}\n',i)+3
    if 'tMine.PushBack' not in t[i:j]: return t
    t=t[:i]+'__forceinline MemberInfo* MemberInfo::ApplyHere(const IntSettings& tOther)\n{\n    ((IntSettings*)((char*)this + 0x40))->Join(tOther);\n    return this;\n}\n'+t[j:]
    k=t.index('struct IntSettings : Settings' if 'struct IntSettings : Settings' in t else 'struct alignas(16) IntSettings : Settings'); k=t.index('    // These settings joined with others, as a new object.\n',k)
    return t[:k]+JOINM+t[k:]
def natural(t):
    # the array's own form: the room it makes comes from a function, and the overflow check follows it
    m=re.search(r'    void PushBack\(const Entry& tEntry\)\n    \{\n.*?\n    \}\n',t,re.S)
    if m: t=t.replace(m.group(0),NAT,1)
    if HB[0] in t:
        t=t.replace(HB[0],NATJ,1).replace(PN,'\n',1)
    return t
def here(t,hv=0):
    k='    // Joins the settings of a number member with this one\'s.\n'; assert k in t
    t=t.replace(k,'    // Joins the settings of a whole number member with this one\'s.\n    MemberInfo* sub_0000000140F072E0(const struct IntSettings& tOther);   // 0x0000000140F072E0\n    // The same where the compiler put it in place.\n    __forceinline MemberInfo* ApplyHere(const struct IntSettings& tOther);\n\n'+k,1)
    B="""__forceinline MemberInfo* MemberInfo::ApplyHere(const IntSettings& tOther)
{
    IntSettings* pOwn = (IntSettings*)((char*)this + 0x40);
"""+(HB[hv] if 'PushBack(' in t else '')+"""    if (tOther.nFlags & 4)
        pOwn->aLimits[2] = tOther.aLimits[2];
    if (tOther.nFlags & 1)
        pOwn->aLimits[0] = tOther.aLimits[0];
    if (tOther.nFlags & 2)
        pOwn->aLimits[1] = tOther.aLimits[1];
    sub_00000001407EED70((Settings_1407EED70*)pOwn, (const Settings_1407EED70*)&tOther);
    return this;
}

"""
    if 'PushName(' in B:
        m=re.search(r'struct alignas\(16\) IntSettings : Settings\n\{\n.*?\n\};\n',t,re.S).group(0); t=t.replace(m,m[:-3]+PN+'};\n')
    return t.replace('// Registers the class with',B+'// Registers the class with',1)
VEC="""
// %(n)d numbers of one value.
struct %(T)s
{
    %(f)s a[%(n)d];

%(ctor)s};
struct Settings_140F803B0;
void sub_0000000140F803B0(Settings_140F803B0* pThis, Settings_140F803B0* pOther);   // 0x0000000140F803B0
struct Settings_140F07C20;
void sub_0000000140F07C20(Settings_140F07C20* pThis, Settings_140F07C20* pOther);   // 0x0000000140F07C20
struct %(E)s
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    __forceinline ~%(E)s()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = 0;
        }
    }
};

// The settings of a member of %(n)d numbers.
struct alignas(16) %(S)s : Settings
{
    %(T)s aLimits[3];                   // 0x68
    %(E)s tEntries;

    %(S)s();   // 0x%(c)016X
    %(S)s(int nWhich, const %(T)s& tValue) : %(S)s()
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
%(w)s};

"""
PIN="""// A counted reference, a list of them and the named values of a member that holds such a list.
struct Reference
{
    void* p;
    ~Reference();   // 0x00000001407EA300
};
struct ReferenceList
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
    ~ReferenceList();   // 0x00000001407E9A20
};
struct ReferenceEntries
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
    ~ReferenceEntries();   // 0x00000001407EA5F0
};

// The settings of a member that holds a list of references.
struct PinSettings : Settings
{
    Reference aLimits[2];               // 0x68
    ReferenceList tStart;               // 0x78
    ReferenceEntries tEntries;          // 0x88

    PinSettings();   // 0x0000000140F69940
    explicit PinSettings(struct Handler18* pfnCall) : PinSettings()
    {
        tHandler18.Set(sub_00000001403264A0(0), (void*)pfnCall);
    }
};
struct Settings_140F69D70;
void sub_0000000140F69D70(Settings_140F69D70* pThis, Settings_140F69D70* pOther);   // 0x0000000140F69D70
inline MemberInfo* MemberInfo::Apply(const PinSettings& tSettings)
{
    sub_0000000140F69D70((Settings_140F69D70*)((char*)this + 0x40), (Settings_140F69D70*)&tSettings);
    return this;
}

"""
OUTJ="""// The settings of a number member joined with others, as a new object.
// 0x0000000140F76B20
static __declspec(noinline) IntSettings operator<<(const IntSettings& tFirst, const IntSettings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}

"""
def outj(t):
    k='    IntSettings(const IntSettings& tOther);   // 0x0000000140F075D0\n'; assert k in t
    t=t.replace(k,'    __forceinline IntSettings(const IntSettings& tOther)\n        : Settings(tOther), tRange(tOther.tRange), nStart(tOther.nStart), tEntries(tOther.tEntries)\n    {\n    }\n',1)
    t=t.replace('    int aLimits[3];                   // 0x68\n','    IntRange tRange;                    // 0x68\n    int nStart;                         // 0x70\n',1)
    k='    IntSettings(int nWhich, int tValue) : Settings(&tEntries)\n    {\n        aLimits[nWhich] = tValue;\n        nFlags = 1 << nWhich;\n    }\n'; assert k in t
    t=t.replace(k,'    explicit IntSettings(int nStartIn) : Settings(&tEntries)\n    {\n        nStart = nStartIn;\n        nFlags = 4;\n    }\n',1)
    t=t.replace('// The settings of a number member',"""// The smallest and the largest value.
struct IntRange
{
    int nMin;
    int nMax;
};

// The settings of a number member""",1)
    t=t.replace('    __forceinline ~EntryArray()\n','    EntryArray(const EntryArray& tOther);   // 0x0000000140F07550\n    __forceinline ~EntryArray()\n',1)
    a='Handler(const Handler& tOther) { pfnCall'
    if a in t: t=t.replace(a,'Handler(const Handler& tOther) : pObject(0), pfnCall(0) { pfnCall')
    t=t.replace('    Settings(const Settings& tOther)\n','    __forceinline Settings(const Settings& tOther)\n',1)
    i=t.index('// Registers the class with'); b=t[i:].replace('IntSettings(2, ','IntSettings(')
    b='\n'.join(shl(l.replace('.Out(','.With('),'IntSettings') if '.Out(' in l else l for l in b.split('\n'))
    return t[:i]+OUTJ+b
TEXT="""// A text's characters, shared between the strings that hold it.
struct TextData
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                // 0x08
};
struct SharedRef_0000000140614050;
struct Shared_0000000140614050;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
struct TextRef
{
    TextData* pData;
    void Assign(TextData* pOther) { sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)pOther); }
};
struct Text : TextRef
{

    Text() { pData = 0; }
    explicit Text(const char* szText);
    Text(Text&& tOther) { pData = tOther.pData; tOther.pData = 0; }
    Text& operator=(Text&& tOther)
    {
        TextData* pMine = pData;
        pData = tOther.pData;
        tOther.pData = pMine;
        tOther.Assign(0);
        return *this;
    }
    __forceinline ~Text()
    {
        TextData* pOld = pData;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};

Text sub_00000001407E4900(const char* szText);   // 0x00000001407E4900
inline Text::Text(const char* szText)
{
    pData = 0;
    *this = sub_00000001407E4900(szText);
}

struct TextSettings;
TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond);   // 0x0000000140F696D0

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    TextRef aLimits[3];                 // 0x68: the smallest, the largest and the one it starts with
    void* pEntries;                     // 0x80
    unsigned int nEntries;              // 0x88
    unsigned int nCapacity;             // 0x8C

    TextSettings();   // 0x00000001407EA790
    explicit TextSettings(const char* szStart) : TextSettings(Text(szStart)) {}
    explicit TextSettings(const Text& tStart) : TextSettings()
    {
        aLimits[2].Assign(tStart.pData);
        nFlags = 4;
    }
    ~TextSettings();   // 0x00000001407E9E90
};
struct Settings_140F69BA0;
void sub_0000000140F69BA0(Settings_140F69BA0* pThis, Settings_140F69BA0* pOther);   // 0x0000000140F69BA0
inline MemberInfo* MemberInfo::Apply(const TextSettings& tSettings)
{
    sub_0000000140F69BA0((Settings_140F69BA0*)((char*)this + 0x40), (Settings_140F69BA0*)&tSettings);
    return this;
}

"""
def text(t):
    k='    template <class T>\n    __forceinline MemberInfo* Add('; assert k in t
    t=t.replace(k,"    // Joins the settings of a text member with this one's.\n    MemberInfo* Apply(const struct TextSettings& tSettings);\n"+k,1)
    t=t.replace('// Registers the class with',TEXT+'// Registers the class with',1)
    i=t.index('// Registers the class with'); b=re.sub(r'TextSettings\(\?None\)','TextSettings(Text())',t[i:])
    if '#include <intrin.h>' not in t: t='// iblis: std:c++17\n#include <intrin.h>\n'+t[len('// iblis: std:c++17\n'):]; i=t.index('// Registers the class with')
    return t[:i]+'\n'.join(shl(l,'TextSettings') if 'Apply(TextSettings(' in l else l for l in b.split('\n'))
A8INL=(0x140FB9E20,)
A8="""// The value of a list's element, four numbers, left as it is at first.
struct FourNumbers
{
    int a[4];                           // 0x00
    FourNumbers();   // 0x00000001403264A0
    // iblis: differs an empty constructor, folded with the functions that return their argument
};
// The same for four switches.
struct FourSwitches
{
    bool a[4];                          // 0x00
    FourSwitches();   // 0x00000001403264A0
    // iblis: differs an empty constructor, folded with the functions that return their argument
};

// A list member's settings: its limits, the elements it starts with and named values.
struct TraitsA8
{
    int n00;                            // 0x00
    Callback tCallback08;               // 0x08
    Callback tCallback18;               // 0x18
    Callback tCallback28;               // 0x28
    Callback tCallback38;               // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Storage* pStorage;                  // 0x60
    FourNumbers aLimits[2];             // 0x68
    Storage tStart;                     // 0x88
    Storage tStorage;                   // 0x98

    __forceinline TraitsA8() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};
// The same for a list of switches.
struct Traits90
{
    int n00;                            // 0x00
    Callback tCallback08;               // 0x08
    Callback tCallback18;               // 0x18
    Callback tCallback28;               // 0x28
    Callback tCallback38;               // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Storage* pStorage;                  // 0x60
    FourSwitches aLimits[2];            // 0x68
    Storage tStart;                     // 0x70
    Storage tStorage;                   // 0x80

    __forceinline Traits90() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};
"""
VISF=(0x140FB9E20,0x140F62F10)
VIS="""// A counted text reference that is copied out of line, and one that is copied in place.
struct Ref_140614030
{
    TextData* pData;
    Ref_140614030* sub_0000000140614030(const Ref_140614030* pOther);   // 0x0000000140614030
    Ref_140614030(const Ref_140614030& tOther) { sub_0000000140614030(&tOther); }
};
struct TextStart : TextRef
{
    TextStart(const TextStart& tOther)
    {
        pData = tOther.pData;
        if (pData)
            _InterlockedIncrement(&pData->nRefs);
    }
};
struct TextEntries
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
    TextEntries(const TextEntries& tOther) { sub_0000000140F69890((Tail_140F69890*)this, (const Tail_140F69890*)&tOther); }
};

"""
def visible(t):
    t=t.replace("struct TextSettings;\nTextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond);   // 0x0000000140F696D0\n","struct Tail_140F69890;\nTail_140F69890* sub_0000000140F69890(Tail_140F69890* pThis, const Tail_140F69890* pOther);   // 0x0000000140F69890\n"+VIS,1)
    a=t.index("    TextRef aLimits[3]; "); b=t.index("    explicit TextSettings(const char*",a)
    t=t[:a]+"""    Ref_140614030 aLimits[2];           // 0x68: the smallest and the largest
    TextStart tStart;                   // 0x78: the text it starts with
    TextEntries tEntries;               // 0x80

    __forceinline TextSettings(const TextSettings& tOther) = default;
    TextSettings();   // 0x00000001407EA790
"""+t[b:]
    t=t.replace("const Text& tStart) : TextSettings()","const Text& tStartIn) : TextSettings()").replace("aLimits[2].Assign(tStart.pData);","tStart.Assign(tStartIn.pData);")
    t=t.replace("    Handler(const Handler& tOther) { pfnCall","    Handler(const Handler& tOther) : pObject(0), pfnCall(0) { pfnCall",1).replace("    Settings(const Settings& tOther)\n","    __forceinline Settings(const Settings& tOther)\n",1)
    k="struct Settings_140F69BA0;"
    return t.replace(k,"""// The settings of a text member joined with others, as a new object.
// 0x0000000140F696D0
static __declspec(noinline) TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond)
{
    TextSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

"""+k,1)
def starts(t):
    k='// Registers the class with'
    out=''
    for n,a,c in (('NumberStart','140F6BE30','that starts with a value'),('NumberLowest','140F6BE80','with a smallest value')):
        if n+'(' in t: out+='// The settings of a number member %s.\nNumberSettings sub_0000000%s(const float& tValue);   // 0x0000000%s\n\n'%(c,a,a); t=t.replace(n+'(','sub_0000000%s('%a)
    return t.replace(k,out+k,1)
DTF=(0x140F00BB0,0x140F741B0)
def dtors(t):
    a="""    __forceinline ~EntryArray()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = 0;
        }
    }
"""
    assert a in t
    t=t.replace(a,"""    ~EntryArray()
    {
        if (pData)
        {
            FreeMemory(pData);
            pData = 0;
        }
    }
""",1)
    k='inline void* AllocateObject('; i=t.rindex('\n\n',0,t.index(k))+2
    t=t[:i]+"""// The free hook when one is installed, the default release otherwise.
// 0x00000001407E3010
inline void FreeMemory(void* pMemory, int nFlags = 0)
{
    if (!pMemory)
        return;
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}

"""+t[i:]
    for n in ('IntSettings','NumberSettings'):
        k='    %s(const %s& tOther);   // 0x0000000140F075D0\n'%(n,n)
        if k in t: t=t.replace(k,k+'    // 0x00000001407EA2B0\n    ~%s() {}\n'%n,1)
    return t
LATEDEF={
'LateCaption(':"""// The settings that hold a caption, built out of line.
// 0x0000000140F6BC30
static __declspec(noinline) Settings LateCaption(const char* szCaption)
{
    return Settings(szCaption);
}
""",
'LateHidden(':"""// The settings that hold only the flag 16, built out of line.
// 0x0000000140F6BCB0
static __declspec(noinline) Settings LateHidden()
{
    return Settings(HIDDEN);
}
""",
'LateKind(':"""// The settings that hold a kind, built out of line.
// 0x0000000140F6BC70
static __declspec(noinline) Settings LateKind(int nKind)
{
    return Settings(nKind);
}
""",
'NumberStart(':"""// The settings of a number member that starts with a value, built out of line.
// 0x0000000140F6BE30
static __declspec(noinline) NumberSettings sub_0000000140F6BE30(const float& tValue)
{
    return NumberSettings(2, tValue);
}
inline NumberSettings NumberStart(float tValue) { return sub_0000000140F6BE30(tValue); }
""",
'NumberLowest(':"""// The settings of a number member with a smallest value, built out of line.
// 0x0000000140F6BE80
static __declspec(noinline) NumberSettings sub_0000000140F6BE80(const float& tValue)
{
    return NumberSettings(0, tValue);
}
inline NumberSettings NumberLowest(float tValue) { return sub_0000000140F6BE80(tValue); }
""",
'sub_00000001407E3050(':"""// Infinity.
// 0x00000001407E3050
static __declspec(noinline) float sub_00000001407E3050()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
}
"""}
def late(t):
    k='// Registers the class with'; i=t.index(k); body=t[i:]; h=t[:i]
    body=body.replace("('flt?',)",'sub_00000001407E3050()')
    body=re.sub(r'Apply(?:Here)?\(Late ','sub_0000000140F07240(',body)
    Ts=[T for T in ('IntSettings','NumberSettings') if re.search(r'struct (?:alignas\(16\) )?%s : Settings'%T,h)]
    if 'LateHidden' in body and 'enum Mark' not in h: h=h.replace('    explicit Settings(const char* szCaptionIn)','@@',1); m=re.search(r'@@.*?\n    \}\n',h,re.S).group(0); h=h.replace(m,m.replace('@@','    explicit Settings(const char* szCaptionIn)')+m.replace('@@','    explicit Settings(Mark)').replace('        szCaption = szCaptionIn;\n','').replace('        p60 = 0;\n','        szCaption = 0;\n        p60 = 0;\n').replace('    }\n','        nFlags = HIDDEN;\n    }\n'),1).replace('// What a member\'s editor shows','// A flag that some members carry; what it does is not known.\nenum Mark { HIDDEN = 16 };\n\n// What a member\'s editor shows',1)
    if 'LateKind' in body and 'explicit Settings(int n' not in h: h=h.replace('    explicit Settings(const char* szCaptionIn)','@@',1); m=re.search(r'@@.*?\n    \}\n',h,re.S).group(0); h=h.replace(m,m.replace('@@','    explicit Settings(const char* szCaptionIn)')+m.replace('@@','    explicit Settings(int nKind)').replace('        szCaption = szCaptionIn;\n','').replace('        n50 = 0;\n','        n50 = nKind;\n').replace('        p60 = 0;\n','        szCaption = 0;\n        p60 = 0;\n').replace('    }\n','        nFlags = 8;\n    }\n'),1)
    # destructors out of line
    h=re.sub(r'    (?:__forceinline )?~EntryArray\(\)\n    \{\n.*?\n    \}\n','',h,flags=re.S)
    if 'PUSH' in body:
        h=h.replace('struct EntryArray\n{\n','struct Index_140F69CE0\n{\n    int nValue;\n    Index_140F69CE0(const Index_140F69CE0& tOther);\n};\nstruct EntryArray\n{\n',1).replace('    int PushBack(const Entry& tEntry)\n','    // The same as PushBack, out of line.\n    Index_140F69CE0 Add(const Entry& tEntry);   // 0x0000000140F69CE0\n    int PushBack(const Entry& tEntry)\n',1)
    h=h.replace('// What a member\'s editor shows','// Says that a part of the settings is built out of line.\nenum Push { PUSH };\nenum PushB { PUSHB };\n\n// What a member\'s editor shows',1) if 'PUSH' in body else h
    if 'PUSHB' in body: h=h.replace('    Settings() : nFlags(0)\n','    explicit Settings(struct EntryArray** ppEntries);\n    Settings() : nFlags(0)\n',1)
    ap=''
    for T in Ts:
        c='    %s(const %s& tOther);   // 0x0000000140F075D0\n'%(T,T); assert c in h,T
        x=c+'    ~%s();   // 0x00000001407EA2B0\n'%T
        if '%s(PUSH,'%T in body: x+='    %s(Push, const char* szName, int nValue) : Settings(&tEntries) { tEntries.Add(Entry(szName, nValue)); }\n'%T
        if '%s(PUSHB,'%T in body: x+='    %s(PushB, const char* szName, int nValue) : Settings((EntryArray**)&tEntries) { tEntries.Add(Entry(szName, nValue)); }\n'%T
        h=h.replace(c,x,1)
        ap+='    MemberInfo* sub_0000000140F07240(const struct %s& tSettings);   // 0x0000000140F07240\n'%T
    q='    template <class T>\n    __forceinline MemberInfo* Add('; assert q in h
    h=h.replace(q,'    // The same as Apply, out of line.\n'+ap+q,1)
    out=''
    for a,b in LATEDEF.items():
        if a in body: out+=b+'\n'
    if 'LateNamed(' in body: out+='IntSettings sub_0000000140F69800(const char* szName, const int& nValue);   // 0x0000000140F69800\ninline IntSettings LateNamed(const char* szName, int nValue) { return sub_0000000140F69800(szName, nValue); }\n\n'
    code=re.sub(r'"(?:[^"\\\\]|\\\\.)*"','""',body)
    for T in Ts:
        out+="""// The settings joined with others of the same kind, as a new object.
// 0x0000000140F072B0
static __declspec(noinline) %s operator<<(const %s& tFirst, const %s& tSecond)
{
    %s tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}
// The same with settings that any member has.
// 0x0000000140F07210
static __declspec(noinline) %s operator<<(const %s& tFirst, const Settings& tSecond)
{
    %s tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

"""%((T,)*7)
    if 'emmintrin' not in h: h=h.replace('// iblis: std:c++17\n','// iblis: std:c++17\n#include <emmintrin.h>\n',1)
    return tidy(h+out+body)
def tidy(t):
    # the forms that made 0x140F88E00 equal: values by reference down to the constructor, bodies for the out-of-line parts, '>>' for settings of the same kind
    k='// Registers the class with'
    t=re.sub(r'inline (?:IntSettings LateNamed|NumberSettings Number(?:Start|Lowest))\([^\n]*\n','',t)
    i=t.index(k); h,b=t[:i],t[i:]
    b=b.replace('NumberStart(','sub_0000000140F6BE30(').replace('NumberLowest(','sub_0000000140F6BE80(').replace('LateNamed(','sub_0000000140F69800(')
    for x in ('IntSettings(','NumberSettings(','sub_0000000140F69800(','sub_0000000140F6BE30(','sub_0000000140F6BE80('): b=b.replace(' << '+x,' >> '+x)
    for T in ('IntSettings','NumberSettings'):
        h=h.replace('    %s(const char* szName, int nValue) : Settings(&tEntries)'%T,'    %s%s(const char* szName, const int& nValue) : Settings(&tEntries)'%('__forceinline ' if T[0]=='I' else '',T))
        h=h.replace('%s operator<<(const %s& tFirst, const %s& tSecond)'%(T,T,T),'%s operator>>(const %s& tFirst, const %s& tSecond)'%(T,T,T))
    h=h.replace('IntSettings sub_0000000140F69800(const char* szName, const int& nValue);   // 0x0000000140F69800\n','''// The settings of a number member with one named value, built out of line.
// 0x0000000140F69800
static __declspec(noinline) IntSettings sub_0000000140F69800(const char* szName, const int& nValue)
{
    return IntSettings(szName, nValue);
}
''')
    h=h.replace('    explicit Settings(struct EntryArray** ppEntries);\n','    explicit Settings(struct EntryArray** ppEntries);   // 0x00000001407EEC90\n')
    if 'return NumberSettings(2, tValue);' in h or 'return NumberSettings(0, tValue);' in h:
        c=re.search(r'    ~NumberSettings\(\);[^\n]*\n',h).group(0)
        H=''.join('        tHandler%s.pObject = 0;\n        tHandler%s.pfnCall = 0;\n'%(x,x) for x in ('08','18','28','38'))
        h=h.replace(c,c+'''    // The same as the first constructor, with the fields cleared in the order of the out-of-line functions.
    NumberSettings(Late, int nWhich, const float& tValue) : Settings(LATE, &tEntries)
    {
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        aLimits[nWhich] = tValue;
%s        nFlags = 1 << nWhich;
    }
'''%H,1)
        h=h.replace('return NumberSettings(2, tValue);','return NumberSettings(LATE, 2, tValue);').replace('return NumberSettings(0, tValue);','return NumberSettings(LATE, 0, tValue);')
        h=h.replace('// What a member\'s editor shows','enum Late { LATE };\n\n// What a member\'s editor shows',1)
        h=h.replace('    Settings() : nFlags(0)\n','    Settings(Late, struct EntryArray* pEntries) : nFlags(0) { p60 = pEntries; }\n    Settings() : nFlags(0)\n',1)
    return h+b
def pin(t):
    k='    template <class T>\n    __forceinline MemberInfo* Add('; assert k in t
    t=t.replace(k,"    // Joins the settings of a member that holds a list of references with this one's.\n    MemberInfo* Apply(const struct PinSettings& tSettings);\n"+k,1)
    return t.replace('// Registers the class with',PIN+'// Registers the class with',1)
def shl(x,S):
    def close(s,j):
        d=0;q=False
        while 1:
            c=s[j]
            if q:
                if c=='\\': j+=1
                elif c=='"': q=False
            elif c=='"': q=True
            elif c=='(': d+=1
            elif c==')':
                d-=1
                if d==0: return j
            j+=1
    i=x.index(S+'('); j=close(x,i+len(S)); r=x[:j+1]; j+=1
    while x.startswith('.With(',j):
        k=close(x,j+5); r+=' << '+x[j+6:k]; j=k+1
    return r+x[j:]
def vec(t,T):
    out=''; ap=''
    for S,Tn,n,c,ja in (('Vec3Settings','Vec3',3,0x140F07F10,'0000000140F07C20'),('Vec4Settings','Vec4',4,0x140F5D2B0,'0000000140F803B0')):
        if S not in T: continue
        body=t[t.index('// Registers the class with'):]
        f='int' if re.search(r'\b%s\(\d+\)'%Tn,body) else 'float'
        ctor=''
        if re.search(r'\b%s\('%Tn,body):
            if re.search(r'\b%s\([^(),]+,'%Tn,body): ctor+='    %s(%s) { %s }\n'%(Tn,', '.join('%s %s'%(f,x) for x in 'xyzw'[:n]),' '.join('a[%d] = %s;'%(i,x) for i,x in enumerate('xyzw'[:n])))
            if re.search(r'\b%s\([^(),]+\)'%Tn,body): ctor+='    explicit %s(%s x) { %s }\n'%(Tn,f,' '.join('a[%d] = x;'%i for i in range(n)))
        if ctor: ctor='    %s() {}\n'%Tn+ctor
        if n==3: w="""    // The settings of the first, joined with others.
    Vec3Settings With(const Settings& tOther) const;
"""
        else: w="""    Vec4Settings(const Vec4Settings& tOther);   // 0x0000000140F801A0
    // These settings joined with others, as a new object.
    Vec4Settings With(const Settings& tOther) const
    {
        Vec4Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
"""
        x=VEC%dict(n=n,T=Tn,f=f,ctor=ctor,E='Entries%d'%n,S=S,c=c,w=w)
        x=re.sub(r'struct Settings_(140F803B0|140F07C20);\nvoid[^\n]*\n',lambda m:m.group(0) if m.group(1)==ja[-9:] else '',x)
        if n==4 and '.With(' not in ''.join(re.findall(r'Apply\(Vec4Settings.*',body)): x=x.replace(w,'')
        out+=x
        ap+="""    // Joins the settings of a member of %d numbers with this one's.
    MemberInfo* Apply(const struct %s& tSettings);
"""%(n,S)
        if n==3 and '.With(' in ''.join(re.findall(r'Apply\(Vec3Settings.*',body)): out+="""Vec3Settings sub_0000000140F07000(const Vec3Settings& tFirst, const Settings& tSecond);   // 0x0000000140F07000
inline Vec3Settings Vec3Settings::With(const Settings& tOther) const
{
    return sub_0000000140F07000(*this, tOther);
}

"""
        out+="""inline MemberInfo* MemberInfo::Apply(const %s& tSettings)
{
    sub_%s((struct Settings_%s*)((char*)this + 0x40), (struct Settings_%s*)&tSettings);
    return this;
}

"""%(S,ja,ja[-9:],ja[-9:])
        for g in sorted(set(re.findall(r'\b%s\(\d, g_(\w{16})\)'%S,body))): out+='extern const %s g_%s;   // 0x%s\n'%(Tn,g,g)
        if 'sub_0000000140EDB560' in body and 'float sub_0000000140EDB560' not in out: out+='float sub_0000000140EDB560();   // 0x0000000140EDB560\n'
        if 'PlusInfinity' in body and 'PlusInfinity' not in out: out+="""inline float PlusInfinity()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
}
"""
    if 'Vec3Settings' in T:
        i=out.index('// The settings of a member of 3 numbers.'); h=out[:i]; o3=out[i:]
        h+="// The smallest and the largest value.\nstruct Range3\n{\n    Vec3 tMin;\n    Vec3 tMax;\n};\n\n"
        o3=o3.replace('    Vec3 aLimits[3];                   // 0x68\n    Entries3 tEntries;','    Range3 tRange;                      // 0x68\n    Vec3 tStart;                        // 0x80\n    Entries3 tEntries;                  // 0x90',1)
        assert set(re.findall(r'Vec3Settings\((\d),',body))<={'2'}; body2=body
        o3=o3.replace("""    Vec3Settings(int nWhich, const Vec3& tValue) : Vec3Settings()
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;""","""    explicit Vec3Settings(const Vec3& tStartIn) : Vec3Settings()
    {
        tStart = tStartIn;
        nFlags = 4;""")
        if 'sub_0000000140F07000(const' in o3:
            o3=o3.replace("Vec3Settings sub_0000000140F07000(const Vec3Settings& tFirst, const Settings& tSecond);   // 0x0000000140F07000\n","""// The settings of a member joined with others, as a new object.
// 0x0000000140F07000
static __declspec(noinline) Vec3Settings sub_0000000140F07000(const Vec3Settings& tFirst, const Settings& tSecond)
{
    Vec3Settings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

""")
            o3=o3.replace("    Vec3Settings();   //","    __forceinline Vec3Settings(const Vec3Settings& tOther)\n        : Settings(tOther), tRange(tOther.tRange), tStart(tOther.tStart), tEntries(tOther.tEntries)\n    {\n    }\n    Vec3Settings();   //",1)
            h=h.replace("    __forceinline ~Entries3()","    Entries3(const Entries3& tOther);   // 0x0000000140F07730\n    __forceinline ~Entries3()")
            a='Handler(const Handler& tOther) { pfnCall'; assert a in t; t=t.replace(a,'Handler(const Handler& tOther) : pObject(0), pfnCall(0) { pfnCall')
            t=t.replace('    Settings(const Settings& tOther)\n','    __forceinline Settings(const Settings& tOther)\n',1)
        i=t.index('// Registers the class with'); t=t[:i]+t[i:].replace('Vec3Settings(2, ','Vec3Settings('); out=h+o3
    k='    template <class T>\n    __forceinline MemberInfo* Add('; assert k in t
    t=t.replace(k,ap+k,1)
    return t.replace('// Registers the class with',out+'\n// Registers the class with',1)
def capstone_dis(va):
    import dasm,capstone
    return capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(dasm.rd(va,dasm.F[va]),va)
def builder(va,verbose=0):
    P=plan(va)
    for p in P:
        for e in p['ap']:
            if '?' in re.sub(r'"(?:[^"\\]|\\.)*"','',e[0]): print('unread',p['name'],e[0][:300])
    auto.OPT[:]=[]; s,_=auto.gen(va,0); bd=s[s.index('// Registers the class'):]
    N=re.findall(r'(?:Add(?:First)?<\w+>|sub_\w+)\((?:pClass, )?"([^"]*)"',bd)
    # the calls that name nothing in the image keep their place
    if verbose:
        print(N); [print(p) for p in P]
    if len(N)!=len(P): print('members differ',len(N),len(P),N,[p.get('name') for p in P])
    M={};F=[];T=set()
    for n,p in zip(N,P):
        l=[]
        for x,k in p['ap']:
            fl=p['fn'] in FLOATM or 'f)' in re.sub(r'"[^"]*"','',x); y=conv(x,fl); typ='IntSettings(' in re.sub(r'"(?:[^"\\]|\\.)*"','',y); l.append(('ApplyHere ' if k=='base' and typ else 'Call ' if k=='call' else 'Late ' if k=='late' else '')+y); q=re.sub(r'"(?:[^"\\]|\\.)*"','""',y)
            T|={t for t in ('NumberSettings','IntSettings','SwitchSettings') if t in q or t=='NumberSettings' and 'NumberStart' in q}; T|={'here'} if k in('base','call') and typ else set(); T|={'names'} if ('("", ' in q or 'Settings(g_' in q) else set()
            if re.search(r'(?<!\w)Settings\(\d',q): T.add('nk')
            for h in re.findall(r'\(Handler(\w\w)\*\)',q): T.add('H'+h)
            T|={v for v in('Vec3Settings','Vec4Settings','PinSettings','TextSettings') if v in q}
            for f in re.findall(r'sub_(\w{16})',q.replace('sub_0000000140EDB560','')):
                if int(f,16) not in F: F.append(int(f,16))
            if re.match(r'(?<!\w)Settings.*With\((Number|Int|Switch)',q): T.add('fro')
        if l: M[n]=l
    ks=['nat','ncap','non']+(['nkind'] if 'nk' in T else [])+['copy']
    def b(o,w):
        if not M:
            auto.OPT[:]=list(o); t='// iblis: std:c++17\n'+auto.gen(va,w)[0]
            if any('cat' in p for p in P) and '->Category(' not in t:
                L=t.split('\n'); k=-1
                for i,l in enumerate(L):
                    if re.match(r'\s+(AddFirst<|->Add<)',l):
                        k+=1
                        if 'cat' in P[k]: e=';' if l.endswith(';') else ''; L[i]=l.rstrip(';')+'\n        ->Category("%s")'%P[k]['cat']+e
                t=cat('\n'.join(L))
            if b.lists and CL_OLD in t: t=lists(t)
            if not b.al: t=t.replace('struct alignas(16) ','struct ')
            return t
        M2={n:[swapfirst(x) if b.fr and (b.fr is True or n in b.fr) else x for x in l] for n,l in M.items()}
        t=mk(va,M2,ks,F,opt=o,w=w,sws='SwitchSettings' in T)
        t=re.sub(r'Apply\(ApplyHere ','ApplyHere(',t); t=re.sub(r'Apply\(Call ','sub_0000000140F072E0(',t)
        if 'SwitchSettings' in T: t=aps(t)
        if T&{'NumberSettings','IntSettings'}:
            t=num(t,'int' if 'NumberSettings' not in T else 'float')
            if 'names' in T: t=names(t)
            if 'BETWEEN' in t:
                k=re.search(r'    NumberSettings\(const NumberSettings& tOther\);',t).group(0); fl_='float' if 'NumberSettings' in T else 'int'
                t=t.replace(k,'    NumberSettings(Between, %s tSmallest, %s tLargest) : Settings(&tEntries) { aLimits[0] = tSmallest; aLimits[1] = tLargest; nFlags = 3; }\n'%(fl_,fl_)+k,1).replace('// The settings of a number member','enum Between { BETWEEN };\n\n// The settings of a number member',1)
            if 'NumberSettings' not in T: t=re.sub(r'\bNumberSettings\b','IntSettings',t)
            elif 'IntSettings' in T:
                i=t.index('// The settings of a number member'); j=t.index('// Registers the class',i); Q=t[i:j]
                t=t[:j]+'// The same for a whole number.\n'+Q[Q.index('struct alignas'):].replace('NumberSettings','IntSettings').replace('float ','int ').replace('float tS','int tS').replace('float tL','int tL').replace('int tValue','int nValue').replace('= tValue','= nValue')+t[j:]
                k=APN; t=t.replace(k,k+k[k.index('    MemberInfo* Apply'):].replace('NumberSettings','IntSettings'),1)
        for h in ('18','28','38'):
            if 'H'+h in T:
                m=re.search(r'    explicit Settings\(void\* pfnCall\).*?\n    \}\n',t,re.S).group(0)
                t=t.replace(m,m+m.replace('void* pfnCall','struct Handler%s* pfnCall'%h).replace('tHandler08.Set(sub_00000001403264A0(0), pfnCall)','tHandler%s.Set(sub_00000001403264A0(0), (void*)pfnCall)'%h),1)
        if 'here' in T: t=here(t,b.hv)
        if b.nk:
            t=re.sub(r'(    explicit Settings\(int n\)) : nFlags\(8\)\n    \{\n(.*?)        n50 = n;\n(.*?)    \}\n',lambda m: m.group(1)+(' : nFlags(0)' if b.nk<3 else ' : nFlags(8)')+'\n    {\n'+m.group(2)+(m.group(3) if b.nk!=2 else '')+('        n50 = 0;\n' if b.nk==4 else '')+'        n50 = n;\n'+(m.group(3) if b.nk==2 else '')+('        nFlags = 8;\n' if b.nk<3 else '')+'    }\n',t,flags=re.S)
        ty=[y for y in TY if re.search(r'(?<!\w)Settings\((?:\(\w+\*\)\w+|"(?:[^"\\]|\\.)*"|\d+)\)\.With\(%s'%y,t[t.index('// Registers the class with'):])]
        if ty: t=fros(t,ty)
        for n_,f_ in b.second:   # a folded second instance of a callback
            i=t.index('"%s"'%n_,t.index('// Registers the class with')); j=t.index(f_,i); t=t[:j]+f_+'_Second'+t[j+len(f_):]
            m=re.search(r'^[^\n]*\b%s\([^\n]*;   // 0x\w+\n'%f_,t,re.M).group(0)
            if f_+'_Second(' not in t: t=t.replace(m,m+m.replace(f_,f_+'_Second'),1)
        if any('cat' in p for p in P): t=cat(t)
        if b.natj: t=joinm(natural(t))
        if b.swap: t=t.replace('        szCaption = szCaptionIn;\n        p60 = 0;\n','        p60 = 0;\n        szCaption = szCaptionIn;\n')
        if T&{'Vec3Settings','Vec4Settings'}: t=vec(re.sub(r'Vec3\((\d{8,})\)',v3b,t),T)
        if 'Settings(HIDDEN)' in t:
            m=re.search(r'    explicit Settings\(const char\* szCaptionIn\).*?\n    \}\n',t,re.S).group(0)
            t=t.replace(m,m+m.replace('const char* szCaptionIn','Mark').replace('        szCaption = szCaptionIn;\n','').replace('        p60 = 0;\n','        szCaption = 0;\n        p60 = 0;\n').replace('    }\n','        nFlags = HIDDEN;\n    }\n'),1).replace('// What a member\'s editor shows','// A flag that some members carry; what it does is not known.\nenum Mark { HIDDEN = 16 };\n\n// What a member\'s editor shows',1)
        gn=sorted(set(re.findall(r'(?:Int|Number)Settings\((g_\w{16}), ',t)))
        if gn: t=t.replace('// Registers the class with',''.join('extern const char* %s;   // 0x%s\n'%(g,g[2:]) for g in gn)+'// Registers the class with',1)
        if 'PinSettings' in T: t=pin(t)
        if 'TextSettings' in T: t=text(t)
        if va in VISF: t=visible(t)
        if 'TextSettings' in T and 'TextSettings("' not in t:
            t=re.sub(r'Text sub_00000001407E4900\(const char\* szText\);[^\n]*\ninline Text::Text\(const char\* szText\)\n\{.*?\n\}\n\n','',t,flags=re.S)
            t=t.replace('    explicit Text(const char* szText);\n','').replace('    explicit TextSettings(const char* szStart) : TextSettings(Text(szStart)) {}\n','')
        if va in DTF: t=dtors(t)
        if '.Out(' in t: t=outj(t)
        if '.sub_X' in t or 'Apply(Late ' in t: t=late(t)
        elif 'NumberStart(' in t or 'NumberLowest(' in t: t=starts(t)
        if 'Vec3Settings' in T:
            t='\n'.join(shl(l,'Vec3Settings') if 'Apply(Vec3Settings(' in l else l for l in t.split('\n'))
            t=t.replace('Vec3Settings sub_0000000140F07000(const','Vec3Settings operator<<(const')
            t=re.sub(r'inline Vec3Settings Vec3Settings::With.*?\n}\n\n','',t,flags=re.S).replace("    // The settings of the first, joined with others.\n    Vec3Settings With(const Settings& tOther) const;\n",'')
        if not b.al: t=t.replace('struct alignas(16) ','struct ')
        if 'struct TraitsA8' in t and va in A8INL: t=re.sub(r'struct TraitsA8\n\{.*?\n\};\n',lambda m:A8,t,flags=re.S); t=re.sub(r'(struct Member3 : Member3Base\n\{\n    )Traits80 ',r'\1Traits90 ',t); t=re.sub(r'// A member.s settings when it keeps two strings\.\nstruct Traits80\n\{.*?\n\};\n','',t,flags=re.S)
        if '* pLast =' not in t: t=re.sub(r'\n    pLast = [^\n]*','',t)
        if b.lists: t=lists(t)
        import late2; t=late2.extra(t,b.C)
        t=re.sub(r"pObject /\*\('plus', [^\n]*?, (\d+)\)\*/",lambda m:'pObject + 0x%X'%int(m.group(1)),t)
        return t
    import dasm,collections; b.C=collections.Counter(i.op_str[2:] for i in capstone_dis(va) if i.mnemonic=='call' and i.op_str.startswith('0x'))
    b.T=T; b.M=M; b.swap=True; b.lists=True; b.natj=True; b.al=1; b.nk=2; b.fr=False; b.hv=0; b.second=[]; return b
if __name__=='__main__':
    for v in D._a[1:]:
        V=int(v,16); b=builder(V)
        try: L=list(allo(b,1))
        except AssertionError as e: print(v,'assert',str(e)[:200]); raise
        run(V,L,'fu',top=3,show=1500)
