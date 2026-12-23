from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='140B489D0'; s=open(f'{W}{v}/a0.cpp').read()
a=s.index(f"struct Value_{v}"); b=s.index(f"struct Entry_{v}")
n=0
def put(vd,ini):
    global n
    t=s[:a]+vd.replace("VV",v)+s[b:]
    t=rep(t,f"pEntry->tValue = Value_{v}();",ini.replace("VV",v)); w(v,f'c{n:02d}',t); n+=1
mem=["    unsigned int n08;                       // 0x08\n    unsigned int n0C;                       // 0x0C\n","    int a08[2];                             // 0x08\n","    float f08;                              // 0x08\n    float f0C;                              // 0x0C\n","    unsigned int n08;                       // 0x08\n    float f0C;                              // 0x0C\n"]
ini=["n08(0), n0C(0) {}","a08{ 0, 0 } {}","f08(0.0f), f0C(0.0f) {}","n08(0), f0C(0.0f) {}"]
for m,i in zip(mem,ini):
    I="struct Inner_VV\n{\n    void* p00;                              // 0x00\n"+m+"\n    Inner_VV() : p00(nullptr), "+i+"\n};\n"
    put(I+"struct Value_VV\n{\n    Inner_VV t;\n};\n","new (&pEntry->tValue) Value_VV();")
    put(I+"struct Value_VV\n{\n    Inner_VV t;\n};\n","new (&pEntry->tValue) Value_VV;")
    put(I+"struct Value_VV : Inner_VV\n{\n};\n","new (&pEntry->tValue) Value_VV();")
    put("struct Second_VV\n{\n"+m.replace("0x08","0x00").replace("0x0C","0x04")+"\n    Second_VV() : "+i+"\n};\nstruct Value_VV\n{\n    void* p00;                              // 0x00\n    Second_VV t08;                          // 0x08\n\n    Value_VV() : p00(nullptr) {}\n};\n","new (&pEntry->tValue) Value_VV();")
    put("struct Second_VV\n{\n"+m.replace("0x08","0x00").replace("0x0C","0x04")+"\n    Second_VV() : "+i+"\n};\nstruct First_VV { void* p; First_VV() : p(nullptr) {} };\nstruct Value_VV\n{\n    First_VV t00;                           // 0x00\n    Second_VV t08;                          // 0x08\n};\n","new (&pEntry->tValue) Value_VV();")
