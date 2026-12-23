from atom import w,W
from w2 import mk,s
import itertools
BLK="struct Block_V\n{\n    float a[4];\n};\nstruct Element_V\n{\n    Block_V a[8];\n};\n"
mk('14057B970','d0',BLK); p=f'{W}14057B970/d0.cpp'; t=open(p).read(); open(p,'w').write(t.replace("inline void CopyRange","__forceinline void CopyRange"))
Q=s.replace("*p, *pTo","*p, *pTo")
def mv(v,name,el,destroy,decl):
    a=s.index("struct Element_14041F1B0"); b=s.index("inline void CopyRange"); c=s.index("struct Array_14041F1B0")
    t=s[:a]+el+decl+'''
FORCE void MoveRange(Element_V* pBegin, Element_V* pEnd, Element_V* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_V(static_cast<Element_V&&>(*pBegin));
}

'''+s[c:]
    t=t.replace("CopyRange","MoveRange").replace("CopyElements","MoveElements")
    x="        MoveRange(pTo, pLarge->end(), pSmall->end());\n"; assert x in t
    t=t.replace(x,x+f"        {destroy}(pTo, pLarge->end());\n")
    for n,f in enumerate(("inline","__forceinline")):
        w(v,f'{name}{n}',t.replace("FORCE",f).replace("14041F1B0",v).replace("Element_V","Element_"+v).replace("Ref_V","Ref_"+v))
SH='''// A counted reference: the object and the block that counts it.
struct Ref_V
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Ref_V(Ref_V&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
template <typename T>
inline void Swap(T& tLeft, T& tRight);
'''
EL={'14057AAC0':(SH+"typedef Ref_V Element_V;\ninline void Swap(Ref_V& tLeft, Ref_V& tRight)\n{\n    Swap(tLeft.pObject, tRight.pObject);\n    Swap(tLeft.pRep, tRight.pRep);\n}\n","sub_0000000140548190","struct SharedPtr_140548190;\nvoid sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190\n","SharedPtr_140548190"),
'140534230':(SH+"struct Element_V\n{\n    void* p00;                              // 0x00\n    Ref_V t08;                              // 0x08\n\n    Element_V(Element_V&& tOther) : p00(tOther.p00), t08(static_cast<Ref_V&&>(tOther.t08)) {}\n};\ninline void Swap(Element_V& tLeft, Element_V& tRight)\n{\n    Swap(tLeft.p00, tRight.p00);\n    Swap(tLeft.t08.pObject, tRight.t08.pObject);\n    Swap(tLeft.t08.pRep, tRight.t08.pRep);\n}\n","sub_00000001405381C0","struct Element_1405381C0;\nvoid sub_00000001405381C0(Element_1405381C0* pFirst, Element_1405381C0* pLast);   // 0x00000001405381C0\n","Element_1405381C0"),
'1414E5BE0':(SH+"struct Element_V\n{\n    Ref_V t00;                              // 0x00\n    void* p10;                              // 0x10\n    void* p18;                              // 0x18\n\n    Element_V(Element_V&& tOther) : t00(static_cast<Ref_V&&>(tOther.t00)), p10(tOther.p10), p18(tOther.p18) { tOther.p18 = nullptr; }\n};\ninline void Swap(Element_V& tLeft, Element_V& tRight)\n{\n    Swap(tLeft.t00.pObject, tRight.t00.pObject);\n    Swap(tLeft.t00.pRep, tRight.t00.pRep);\n    Swap(tLeft.p10, tRight.p10);\n    Swap(tLeft.p18, tRight.p18);\n}\n","sub_00000001414E6380","struct Element_1414E6380;\nvoid sub_00000001414E6380(Element_1414E6380* pFirst, Element_1414E6380* pLast);   // 0x00000001414E6380\n","Element_1414E6380")}
for v,(e,d,dc,ty) in EL.items():
    mv(v,'a',e,d,dc)
    for k in '01':
        p=f'{W}{v}/a{k}.cpp'; t=open(p).read().replace(f"{d}(pTo, pLarge->end());",f"{d}(reinterpret_cast<{ty}*>(pTo), reinterpret_cast<{ty}*>(pLarge->end()));"); open(p,'w').write(t)
