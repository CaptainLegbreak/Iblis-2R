from atom import w
import re
v='140A2A9F0'
s=open(f'/home/claude/iblis-2r/work/{v}/d100.cpp').read()
a=s.index("    const unsigned int nFirsts"); b=s.index("    return tLayout;"); h,t=s[:a],s[b:]
k=h.index("struct Builder_"); 
N=("tFirst","tSecond","tThird","tFourth")
def main(call): return ''.join("    "+call(i,n)+"\n" for i,n in enumerate(N))
F={}
F['0']=('''__forceinline void Place_X(Part_X& tPart, const Group_X& tGroup, unsigned int& nSize, bool bFirst)
{
    const unsigned int nCount = tGroup.nCount;
    if (nCount)
    {
        tPart.nCount = nCount;
        tPart.nStride = Stride_X(tGroup.ppItems, nCount);
        if (!bFirst)
            tPart.nOffset = (nSize + 63) & ~63u;
        nSize += tPart.nOffset + tPart.nStride * tPart.nCount;
    }
}
''',lambda i,n:f"Place_X(tLayout.{n}, tDesc.{n}, tLayout.nSize, {'true' if i==0 else 'false'});")
F['1']=('''__forceinline unsigned int Place_X(Part_X& tPart, const Group_X& tGroup, unsigned int nSize)
{
    const unsigned int nCount = tGroup.nCount;
    if (!nCount)
        return 0;
    tPart.nCount = nCount;
    tPart.nStride = Stride_X(tGroup.ppItems, nCount);
    tPart.nOffset = (nSize + 63) & ~63u;
    return tPart.nOffset + tPart.nStride * nCount;
}
''',lambda i,n:f"tLayout.nSize += Place_X(tLayout.{n}, tDesc.{n}, tLayout.nSize);")
F['2']=('''__forceinline void Place_X(Part_X& tPart, const Group_X& tGroup, Layout_X& tLayout)
{
    const unsigned int nCount = tGroup.nCount;
    if (nCount)
    {
        tPart.nCount = nCount;
        tPart.nStride = Stride_X(tGroup.ppItems, nCount);
        tPart.nOffset = (tLayout.nSize + 63) & ~63u;
        tLayout.nSize += tPart.nOffset + tPart.nStride * nCount;
    }
}
''',lambda i,n:f"Place_X(tLayout.{n}, tDesc.{n}, tLayout);")
F['3']=(F['2'][0].replace("        tPart.nOffset = (tLayout.nSize + 63) & ~63u;\n        tLayout.nSize += tPart.nOffset + tPart.nStride * nCount;","        tPart.nOffset = (tLayout.nSize + 63) & ~63u;\n        tLayout.nSize += tPart.nOffset;\n        tLayout.nSize += tPart.nStride * nCount;"),F['2'][1])
F['4']=(F['2'][0].replace("        tPart.nCount = nCount;\n        tPart.nStride = Stride_X(tGroup.ppItems, nCount);\n        tPart.nOffset","        const unsigned int nStride = Stride_X(tGroup.ppItems, nCount);\n        tPart.nCount = nCount;\n        tPart.nStride = nStride;\n        tPart.nOffset"),F['2'][1])
F['5']=(F['4'][0].replace("Part_X& tPart","Part_X* pPart").replace("tPart.","pPart->"),lambda i,n:f"Place_X(&tLayout.{n}, tDesc.{n}, tLayout);")
for q,(f,c) in F.items(): w(v,'e'+q,h[:k]+f.replace("_X","_"+v)+h[k:]+main(c).replace("_X","_"+v)+t)
