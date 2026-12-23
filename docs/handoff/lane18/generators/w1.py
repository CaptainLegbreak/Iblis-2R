from atom import w,W
s=open('/home/claude/iblis-2r/queue/matched/14041F1B0/candidate.cpp').read()
a=s.index("struct Element_14041F1B0"); b=s.index("inline void CopyRange")
def mk(v,n,el): w(v,n,(s[:a]+el.replace('V',v)+"\n"+s[b:]).replace('14041F1B0',v))
F16="struct Block_V\n{\n    ALIGNfloat a[4];\n};\n"
mk('140A5BFA0','a0',F16.replace("ALIGN","")+"struct Element_V\n{\n    Block_V a[2];\n};\n")
mk('140A5BFA0','a1',F16.replace("ALIGN","")+"struct Element_V\n{\n    Block_V tFirst;                         // 0x00\n    Block_V tSecond;                        // 0x10\n};\n")
mk('140A5BFA0','a2',"struct Element_V\n{\n    unsigned long long a[4];\n};\n")
mk('14061B5A0','a0',"struct alignas(16) Element_V\n{\n    float a[20];\n};\n")
mk('14061B5A0','a1',F16.replace("ALIGN","alignas(16) ")+"struct Element_V\n{\n    Block_V a[5];\n};\n")
