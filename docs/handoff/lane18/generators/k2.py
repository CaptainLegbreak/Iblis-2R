from atom import *
from k1 import LOG
v='140C0E000'
s=open(f'{W}{v}/a011.cpp').read(); assert LOG in s
A='"Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag."'; B='"Ambiguous BattleTag!?!  This should be impossible."'
L=lambda x:f'''sub_0000000140BD1C10("\\"AccountStorage\\"", 4, "<>", 0, {x});'''
I="            "
F=[f"if (nResult == 2)\n{I}    {L(B)}\n{I}else\n{I}    {L(A)}",
f"if (nResult != 2)\n{I}    {L(A)}\n{I}else\n{I}    {L(B)}",
f"const char* szError = {A};\n{I}if (nResult == 2)\n{I}    szError = {B};\n{I}{L('szError')}",
f"const char* szError;\n{I}if (nResult == 2)\n{I}    szError = {B};\n{I}else\n{I}    szError = {A};\n{I}{L('szError')}",
f"switch (nResult)\n{I}{{\n{I}case 2:\n{I}    {L(B)}\n{I}    break;\n{I}default:\n{I}    {L(A)}\n{I}    break;\n{I}}}"]
for k,f in enumerate(F): w(v,f'b{k}',s.replace(LOG,f))
a=s.index("        if (tInfos.nCount == 1)"); b=s.index("        else\n        {\n            sub_0000000140BD1C10"); e=s.index("    }\n    return bFound;")
one=s[a:b]
w(v,'c0',s[:a]+one+f"        else if (nResult == 2)\n{I}{L(B)}\n        else\n{I}{L(A)}\n"+s[e:])
