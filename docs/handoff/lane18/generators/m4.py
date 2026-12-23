from atom import w
import re
v='140A2A9F0'
s=open(f'/home/claude/iblis-2r/work/{v}/b00.cpp').read()
s=s.replace("inline unsigned int Stride_140A2A9F0(const Group_140A2A9F0& tGroup)","__forceinline unsigned int Stride_140A2A9F0(const Item_140A2A9F0* const* ppItems, unsigned int nCount)").replace("i < tGroup.nCount","i < nCount").replace("tGroup.ppItems[i]","ppItems[i]")
a=s.index("    if (tDesc.tFirst"); b=s.index("    return tLayout;")
h,t=s[:a],s[b:]
N=("tFirst","tSecond","tThird","tFourth")
def sec(k,n,order,local,sz):
    P=f"tLayout.{n}"; x="" 
    cv=f"n{n[1:]}s"
    o=f"        {P}.nOffset = (tLayout.nSize + 63) & ~63u;\n" if k else ""
    c=f"        {P}.nCount = {cv};\n"; t_=f"        {P}.nStride = Stride_{v}(tDesc.{n}.ppItems, {cv});\n"
    if local==1:
        t_=f"        const unsigned int nStride = Stride_{v}(tDesc.{n}.ppItems, {cv});\n"; 
        st=f"        {P}.nStride = nStride;\n"
    else: st=""
    q=f"{P}.nStride" if local==0 else "nStride"
    z=(f"        tLayout.nSize = {q} * {cv};\n" if k==0 else [f"        tLayout.nSize += {P}.nOffset + {q} * {cv};\n",f"        tLayout.nSize += {q} * {cv} + {P}.nOffset;\n"][sz])
    seq={0:t_+c+st+o+z,1:c+t_+st+o+z,2:t_+st+c+o+z,3:t_+c+st+z.replace(f"{P}.nOffset",f"((tLayout.nSize + 63) & ~63u)") if 0 else t_+o+c+st+z}[order]
    return f"    const unsigned int {cv} = tDesc.{n}.nCount;\n    if ({cv})\n    {{\n{seq}    }}\n"
for o in range(4):
    for l in(0,1):
        for z in(0,1): w(v,f'd{o}{l}{z}',h+''.join(sec(k,n,o,l,z) for k,n in enumerate(N))+t)
