# settings built by joining: On(fn) / On38(fn) / Caption / Kind, each joined by With()
import rgen
HD='''struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Handler() {}
    Handler(const Handler& tOther) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }
    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
};

'''
ST='''// What a member's editor shows and does: flags, four handlers, a kind and a caption. Not original: the empty handlers are
// cleared with SSE stores, from the zeros the original used.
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
    void* p60;                          // 0x60

%s
    // These settings joined with others, as a new object.
    Settings With(const Settings& tOther) const
    {
        Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
};

'''
CP='''    Settings(const Settings& tOther)
        : nFlags(tOther.nFlags), tHandler08(tOther.tHandler08), tHandler18(tOther.tHandler18), tHandler28(tOther.tHandler28),
          tHandler38(tOther.tHandler38), p48(tOther.p48), n50(tOther.n50), szCaption(tOther.szCaption), p60(tOther.p60)
    {
    }

'''
import re,rgen
SCX={'none':rgen.SC['none'],'cap':rgen.SC['cap'],'on':rgen.SC['on'],'kind':'''    // Settings that only name a kind.
    explicit Settings(int n) : nFlags(8), p48(0), n50(n)
    {
'''+rgen.zr(['08','18','28','38','58'])+'    }\n',
'on38':'''    // The same for the fourth handler.
    Settings(int, void* pfnCall) : nFlags(0), p48(0), n50(0)
    {
'''+rgen.zr(['08','18','28','58'])+'''        tHandler38.Set(sub_00000001403264A0(0), pfnCall);
    }
'''}
SCX['cpy']=rgen.SC['cpy']
SCX['cpyk']='''    // A kind, joined with others.
    Settings(int n, const Settings& tOther) : nFlags(8)
    {
        tHandler08.Set(0, 0);
        tHandler18.Set(0, 0);
        tHandler28.Set(0, 0);
        tHandler38.Set(0, 0);
        p48 = 0;
        n50 = n;
        const __m128i tNone58 = {};
        _mm_storeu_si128((__m128i*)&szCaption, tNone58);
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }
'''
SCX['cpy38']='''    // The settings of the fourth handler, joined with others.
    Settings(void* pObject, void* pfnCall, const Settings& tOther) : nFlags(0)
    {
        tHandler08.Set(0, 0);
        tHandler18.Set(0, 0);
        tHandler28.Set(0, 0);
        tHandler38.Set(pObject, pfnCall);
        p48 = 0;
        n50 = 0;
        const __m128i tNone58 = {};
        _mm_storeu_si128((__m128i*)&szCaption, tNone58);
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }
'''
def conv(s,ks,exprs):
    i=s.index('struct Handler\n'); j=s.index('// Registers the class')
    pre='' if 'sub_00000001403264A0(void* pValue);' in s[:i] else rgen.V3264
    if '%s Apply' : pass
    s=s[:i]+pre+HD+ST%(''.join(SCX[k]+'\n' for k in ks)+CP)+s[j:]
    return exprs(s)
