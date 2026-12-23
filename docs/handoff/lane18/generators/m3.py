from atom import w
v='140A2A9F0'
s=open(f'/home/claude/iblis-2r/work/{v}/a00.cpp').read()
i=s.index("inline unsigned int Stride"); types=s[:i].replace("    unsigned int nSize;                     // 0x30\n};","    unsigned int nSize;                     // 0x30\n\n    Layout_140A2A9F0() {}\n};",1)
def mk(ctor,strd,order,add,mem):
    T=types.replace("    Layout_140A2A9F0() {}\n",ctor)
    ST={0:'''inline unsigned int Stride_140A2A9F0(const Group_140A2A9F0& tGroup)
{
    unsigned int nMax = 0;
    for (unsigned int i = 0; i < tGroup.nCount; ++i)
    {
        const Item_140A2A9F0* pItem = tGroup.ppItems[i];
        unsigned int nSize = 32;
        if (pItem)
            nSize = pItem->nFields * 8 + 32;
        nMax = nMax > nSize ? nMax : nSize;
    }
    return (nMax + 31) & ~31u;
}
''',1:'''inline unsigned int ItemSize_140A2A9F0(const Item_140A2A9F0* pItem)
{
    unsigned int nSize = 32;
    if (pItem)
        nSize += pItem->nFields * 8;
    return nSize;
}
inline unsigned int Stride_140A2A9F0(const Group_140A2A9F0& tGroup)
{
    unsigned int nMax = 0;
    for (unsigned int i = 0; i < tGroup.nCount; ++i)
    {
        const unsigned int nSize = ItemSize_140A2A9F0(tGroup.ppItems[i]);
        nMax = nMax > nSize ? nMax : nSize;
    }
    return (nMax + 31) & ~31u;
}
'''}[strd]
    secs=''
    for k,n in enumerate(("tFirst","tSecond","tThird","tFourth")):
        P=f"tLayout.{n}"
        c=f"        {P}.nCount = tDesc.{n}.nCount;\n"; t=f"        {P}.nStride = Stride_{v}(tDesc.{n});\n"; o=f"        {P}.nOffset = (tLayout.nSize + 63) & ~63u;\n"
        if k==0: b=(t+c if order else c+t)+f"        tLayout.nSize = {P}.nStride * {P}.nCount;\n"
        else: b=(t+c if order else c+t)+o+f"        tLayout.nSize += {P}.nOffset + {P}.nStride * {P}.nCount;\n"
        secs+=f"    if (tDesc.{n}.nCount)\n    {{\n{b}    }}\n"
    cl=f"struct Builder_{v}\n{{\n    Layout_{v} sub_0000000140A2A9F0(const Desc_{v}& tDesc);\n}};\n"
    return T+ST+cl+f'''
// Lays the four groups of a table out one after the other: strides are multiples of 32, groups start at multiples of 64.
// 0x0000000140A2A9F0
Layout_{v} Builder_{v}::sub_0000000140A2A9F0(const Desc_{v}& tDesc)
{{
    Layout_{v} tLayout;
{secs}    return tLayout;
}}
'''
CT=["    Layout_140A2A9F0() : nSize(0) {}\n"]
n=0
for st in(0,1):
    for o in(0,1):
        s=mk(CT[0],st,o,0,0).replace("    unsigned int nCount;                    // 0x08\n};\nstruct Layout","    unsigned int nCount;                    // 0x08\n\n    Part_140A2A9F0() : nOffset(0), nStride(0), nCount(0) {}\n};\nstruct Layout")
        w(v,f'b{st}{o}',s)
