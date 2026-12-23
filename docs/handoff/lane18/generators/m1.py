from atom import w
v='1402F61F0'
s=open('/home/claude/iblis-2r/queue/matched/1402F6090/candidate.cpp').read()
h=s[s.index("struct D2SeedStrc"):s.index("// Puts a level beside")]
C="    D2CoordStrc* pLinked = &pLevelLinkData->pLevelCoord[pLevelLinkData->pLink[nIt].nLevelLink];\n"
body=lambda pre,mid:f'''// Puts a level at one of the eight places around the one it links to, on the next of them each time; the first is
// rolled. 0 once every place has been tried.
// 0x00000001402F61F0
int sub_00000001402F61F0(void* pUnused, D2DrlgLevelLinkDataStrc* pLevelLinkData)
{{
{pre}
{mid}
    switch (pLevelLinkData->nRand[0][pLevelLinkData->nIteration])
    {{
    case 0:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY + pLinked->nHeight;
        pCoord->nX = pCoord->nX - pCoord->nWidth / 2 - 8;
        break;
    case 1:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY + pLinked->nHeight;
        pCoord->nX = pCoord->nX + pCoord->nWidth / 2 + 8;
        break;
    case 2:
        pCoord->nX = pLinked->nX - pCoord->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY - pCoord->nHeight / 2 - 8;
        break;
    case 3:
        pCoord->nX = pLinked->nX - pCoord->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY + pCoord->nHeight / 2 + 8;
        break;
    case 4:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY - pCoord->nHeight;
        pCoord->nX = pCoord->nX - pCoord->nWidth / 2 - 8;
        break;
    case 5:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY - pCoord->nHeight;
        pCoord->nX = pCoord->nX + pCoord->nWidth / 2 + 8;
        break;
    case 6:
        pCoord->nX = pLinked->nX + pLinked->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY - pCoord->nHeight / 2 - 8;
        break;
    case 7:
        pCoord->nX = pLinked->nX + pLinked->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY + pCoord->nHeight / 2 + 8;
        break;
    }}
    return 1;
}}
'''
P='''    int nIteration = pLevelLinkData->nIteration;
    if (pLevelLinkData->nRand[1][nIteration] == -1)
    {
        pLevelLinkData->nRand[1][nIteration] = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 7;
        pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = pLevelLinkData->nRand[1][pLevelLinkData->nIteration];
    }
    else
    {
        int nRand = (pLevelLinkData->nRand[0][nIteration] + 1) % 8;
        if (nRand == pLevelLinkData->nRand[1][nIteration])
            return 0;
        pLevelLinkData->nRand[0][nIteration] = nRand;
    }
'''
M=["    D2CoordStrc* pCoord = &pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration];\n    D2CoordStrc* pLinked = &pLevelLinkData->pLevelCoord[pLevelLinkData->pLink[pLevelLinkData->nIteration].nLevelLink];",
"    nIteration = pLevelLinkData->nIteration;\n    D2CoordStrc* pCoord = &pLevelLinkData->pLevelCoord[nIteration];\n    D2CoordStrc* pLinked = &pLevelLinkData->pLevelCoord[pLevelLinkData->pLink[nIteration].nLevelLink];"]
w(v,'a0',h+body(P,M[0])); w(v,'a1',h+body(P,M[1]))
v='140A2A9F0'
def g(loop,store,sizef):
    L='''inline unsigned int Stride_140A2A9F0(const Group_140A2A9F0& tGroup)
{
    unsigned int nMax = 0;
    for (unsigned int i = 0; i < tGroup.nCount; ++i)
    {
        %s
    }
    return (nMax + 31) & ~31u;
}
'''
    ns=["const unsigned int nSize = tGroup.ppItems[i] ? tGroup.ppItems[i]->nFields * 8 + 32 : 32;\n        nMax = nMax > nSize ? nMax : nSize;",
    "const Item_140A2A9F0* pItem = tGroup.ppItems[i];\n        const unsigned int nSize = pItem ? pItem->nFields * 8 + 32 : 32;\n        if (nSize > nMax)\n            nMax = nSize;"][loop]
    secs=''
    for k,n in enumerate(("tFirst","tSecond","tThird","tFourth")):
        off="" if k==0 else f"        tLayout.{n}.nOffset = (tLayout.nSize + 63) & ~63u;\n"
        if store==0:
            secs+=f"    if (tDesc.{n}.nCount)\n    {{\n        tLayout.{n}.nCount = tDesc.{n}.nCount;\n        tLayout.{n}.nStride = Stride_{v}(tDesc.{n});\n{off}"
        else:
            secs+=f"    if (tDesc.{n}.nCount)\n    {{\n        tLayout.{n}.nStride = Stride_{v}(tDesc.{n});\n        tLayout.{n}.nCount = tDesc.{n}.nCount;\n{off}"
        if k==0: secs+=f"        tLayout.nSize = tLayout.{n}.nStride * tLayout.{n}.nCount;\n    }}\n"
        else: secs+=("        tLayout.nSize += " if sizef else "        tLayout.nSize = tLayout.nSize + ")+f"tLayout.{n}.nOffset + tLayout.{n}.nStride * tLayout.{n}.nCount;\n    }}\n"
    return f'''// One thing that a shader table holds: a header of 32 bytes and eight bytes for each field.
struct Item_{v}
{{
    char unk0x00[0x18];
    unsigned int nFields;                   // 0x18
}};
struct Group_{v}
{{
    unsigned int nCount;                    // 0x00
    const Item_{v}* const* ppItems;   // 0x08
}};
struct Desc_{v}
{{
    Group_{v} tFirst;                 // 0x00
    Group_{v} tSecond;                // 0x10
    Group_{v} tThird;                 // 0x20
    Group_{v} tFourth;                // 0x30
}};
struct Part_{v}
{{
    unsigned int nOffset;                   // 0x00
    unsigned int nStride;                   // 0x04
    unsigned int nCount;                    // 0x08
}};
struct Layout_{v}
{{
    Part_{v} tFirst;                  // 0x00
    Part_{v} tSecond;                 // 0x0C
    Part_{v} tThird;                  // 0x18
    Part_{v} tFourth;                 // 0x24
    unsigned int nSize;                     // 0x30
}};

'''+L%ns+f'''
// Lays the four groups of a table out one after the other: strides are multiples of 32, groups start at multiples of 64.
// 0x0000000140A2A9F0
Layout_{v} sub_0000000140A2A9F0(void* pUnused, const Desc_{v}& tDesc)
{{
    Layout_{v} tLayout = {{}};
{secs}    return tLayout;
}}
'''
n=0
for l in(0,1):
    for st in(0,1):
        w(v,f'a{l}{st}',g(l,st,0))
