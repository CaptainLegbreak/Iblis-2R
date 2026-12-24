from atom import w,W
s=open('/home/claude/iblis-2r/queue/matched/1403C6BE0/candidate.cpp').read()
a=s.index("struct Element_1403C6BE0"); b=s.index("inline void CopyRange")
def mk(v,n,el): w(v,n,(s[:a]+el.replace('V',v)+"\n"+s[b:]).replace('1403C6BE0',v))
F16="struct Block_V\n{\n    ALIGNfloat a[4];\n};\n"
mk('1409E92B0','a0',F16.replace("ALIGN","")+"struct Element_V\n{\n    Block_V a[2];\n};\n")
mk('1409E92B0','a1',F16.replace("ALIGN","")+"struct Element_V\n{\n    Block_V tFirst;                         // 0x00\n    Block_V tSecond;                        // 0x10\n};\n")
mk('1409E92B0','a2',"struct Element_V\n{\n    unsigned long long a[4];\n};\n")
mk('1405ABDC0','a0',"struct alignas(16) Element_V\n{\n    float a[20];\n};\n")
mk('1405ABDC0','a1',F16.replace("ALIGN","alignas(16) ")+"struct Element_V\n{\n    Block_V a[5];\n};\n")
