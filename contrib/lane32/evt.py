# evt.py VA.. : the panel event is made whole in each arm (lessons: "The panel event"), instead of choosing text and hash
import re,sys
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v; s=open(p).read()
    H=re.search(r"HashName\w*(?=\(\"PanelManager\"\))",s)[0]
    E=re.search(r"(Event\w*) tEvent\(nTarget, nAction\)",s)[1]
    i=s.index("        const char* szAction;\n"); m=re.compile(r"        Event\w* tEvent\(nTarget, nAction\);\n").search(s,i)
    s=s[:i]+"        %s tEvent = MakePanelEvent(bOpen);\n"%E+s[m.end():]
    k=re.search(r"\n(//[^\n]*\n)*static __forceinline bool SetPanel\w*\(",s).start()
    f='''
// The event that says that a panel opened or closed, made whole in each arm.
inline %s MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return %s(%s("PanelManager"), %s("OpenPanel"));
    return %s(%s("PanelManager"), %s("ClosePanel"));
}
'''%(E,E,H,H,E,H,H)
    s=s[:k]+f+s[k:]
    s=re.sub(r"    void\* pData = nullptr;\n    bool bEnabled = true;\n","    void* pData;\n    bool bEnabled;\n",s)
    s=re.sub(r"(        nTarget = nTargetName;\n        nAction = nActionName;\n)",r"\1        bEnabled = true;\n        pData = nullptr;\n",s)
    s=re.sub(r'extern "C" void _ReadWriteBarrier\(\);\n(#pragma intrinsic\(_ReadWriteBarrier\)\n)?','',s)
    open(p,'w').write(s)
