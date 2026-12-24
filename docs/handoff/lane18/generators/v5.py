from atom import w,W
import re
D={'1408531A0':('140846080','140854250'),'140852DD0':('140845C60','140854430'),'14068EDA0':('140172870','14068CC20')}
for v,(mv,cp) in D.items():
    T='Element_'+v
    s=open(f'{W}{v}/a0.cpp').read()
    L=f"    {T}({T}&& tOther);   // 0x{int(mv,16):016X}\n"; assert L in s
    a=s.index("// The element:")
    for n,(ret,) in enumerate((("void",),(f"{T}*",))):
        t=s[:a]+f"struct {T};\n{ret} sub_{int(mv,16):016X}({T}* pThis, {T}* pOther);   // 0x{int(mv,16):016X}\n"+s[a:].replace(L,f"    {T}({T}&& tOther) {{ sub_{int(mv,16):016X}(this, &tOther); }}\n")
        w(v,f'e{n}',t)
    # an element made of one member
    t=s.replace(f"struct {T}\n{{",f"struct Inner_{v}\n{{").replace(f"    {T}({T}&& tOther);",f"    Inner_{v}(Inner_{v}&& tOther);").replace(f"    {T}(const {T}& tOther);",f"    Inner_{v}(const Inner_{v}& tOther);").replace(f"    ~{T}();",f"    ~Inner_{v}();").replace("\n};\n\n// The standard allocator",f"\n}};\nstruct {T}\n{{\n    Inner_{v} t;\n\n    {T}({T}&& tOther) : t(static_cast<Inner_{v}&&>(tOther.t)) {{}}\n    {T}(const {T}& tOther) : t(tOther.t) {{}}\n}};\n\n// The standard allocator")
    w(v,'e2',t)
