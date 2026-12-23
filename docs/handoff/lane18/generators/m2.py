from atom import w
import itertools,re
W='/home/claude/iblis-2r/work/'
v='1402F61F0'
s=open(W+v+'/a0.cpp').read()
i=s.index("    int nIteration = pLevel"); j=s.index("    D2CoordStrc* pCoord = &")
R0="pLevelLinkData->nRand[0]"; R1="pLevelLinkData->nRand[1]"; IT="pLevelLinkData->nIteration"
roll=lambda a:f"        {a} = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 7;\n        {R0}[{IT}] = {R1}[{IT}];\n"
D="    int nIteration = pLevelLinkData->nIteration;\n"
P=[]
for idx in("nIteration",IT):
    d=D if idx=="nIteration" else ""
    for form in range(6):
        nx=f"({R0}[{idx}] + 1) % 8"
        if form==0: t=f"    if ({R1}[{idx}] == -1)\n    {{\n{roll(R1+'['+idx+']')}    }}\n    else\n    {{\n        const int nNext = {nx};\n        if (nNext != {R1}[{idx}])\n            {R0}[{idx}] = nNext;\n        else\n            return 0;\n    }}\n"
        if form==1: t=f"    if ({R1}[{idx}] != -1)\n    {{\n        const int nNext = {nx};\n        if (nNext == {R1}[{idx}])\n            return 0;\n        {R0}[{idx}] = nNext;\n    }}\n    else\n    {{\n{roll(R1+'['+idx+']')}    }}\n"
        if form==2: t=f"    const int nFirst = {R1}[{idx}];\n    if (nFirst == -1)\n    {{\n{roll(R1+'['+idx+']')}    }}\n    else\n    {{\n        const int nNext = {nx};\n        if (nNext == nFirst)\n            return 0;\n        {R0}[{idx}] = nNext;\n    }}\n"
        if form==3: t=f"    int nNext = {nx};\n    if ({R1}[{idx}] == -1)\n    {{\n{roll(R1+'['+idx+']')}    }}\n    else\n    {{\n        if (nNext == {R1}[{idx}])\n            return 0;\n        {R0}[{idx}] = nNext;\n    }}\n"
        if form==4: t=f"    if ({R1}[{idx}] == -1)\n    {{\n{roll(R1+'['+idx+']')}        goto Place;\n    }}\n    {{\n        const int nNext = {nx};\n        if (nNext == {R1}[{idx}])\n            return 0;\n        {R0}[{idx}] = nNext;\n    }}\nPlace:\n"
        if form==5: t=f"    if ({R1}[{idx}] == -1)\n    {{\n        const int nRoll = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 7;\n        {R1}[{idx}] = nRoll;\n        {R0}[{IT}] = {R1}[{IT}];\n    }}\n    else\n    {{\n        const int nNext = {nx};\n        if (nNext == {R1}[{idx}])\n            return 0;\n        {R0}[{idx}] = nNext;\n    }}\n"
        w(v,f'b{int(idx!="nIteration")}{form}',s[:i]+d+t+"\n"+s[j:])
# two one-dimensional arrays
for f in ('b00','b02','b04','b10','a0'):
    t=open(W+v+f'/{f}.cpp').read()
    t=t.replace("    int nRand[4][15];                       // 0x100\n","    int aCurrent[15];                       // 0x100\n    int aFirst[15];                         // 0x13C\n    char unk0x178[0x1F0 - 0x178];\n")
    w(v,'c'+f,t.replace("nRand[0][","aCurrent[").replace("nRand[1][","aFirst["))
