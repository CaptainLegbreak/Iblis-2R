from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='140B489D0'; s=open(f'{W}{v}/a0.cpp').read()
a=s.index(f"struct Value_{v}"); b=s.index(f"struct Entry_{v}")
def put(n,vd,ini,e=None):
    t=s[:a]+vd.replace("VV",v)+s[b:]
    t=rep(t,f"pEntry->tValue = Value_{v}();",ini.replace("VV",v)); w(v,n,t)
F="struct Value_VV\n{\n    void* p00;                              // 0x00\n    unsigned int n08;                       // 0x08\n    unsigned int n0C;                       // 0x0C\nCT};\n"
C1="\n    Value_VV() : p00(nullptr), n08(0), n0C(0) {}\n"
put('b0',F.replace("CT",C1),"pEntry->tValue = Value_VV();"); put('b1',F.replace("CT",C1),"new (&pEntry->tValue) Value_VV();")
put('b2',F.replace("CT",""),"pEntry->tValue.p00 = nullptr;\n    pEntry->tValue.n08 = 0;\n    pEntry->tValue.n0C = 0;")
put('b3',F.replace("CT","\n    Value_VV() { p00 = nullptr; n08 = 0; n0C = 0; }\n"),"new (&pEntry->tValue) Value_VV();")
v='140B46140'; s=open(f'{W}{v}/a0.cpp').read()
a=s.index(f"struct Value_{v}"); b=s.index(f"struct Entry_{v}")
F="struct Value_VV\n{\n    void* p00;                              // 0x00\n    unsigned int n08;                       // 0x08\n    bool b0C;                               // 0x0C\nCT};\n"
C="\n    Value_VV() : p00(nullptr), n08(0), b0C(false) {}\n"
IN="struct Inner_VV\n{\n    void* p00;                              // 0x00\n    unsigned int n08;                       // 0x08\n    bool b0C;                               // 0x0C\n\n    Inner_VV() : p00(nullptr), n08(0), b0C(false) {}\n};\nstruct Value_VV\n{\n    Inner_VV t;\n};\n"
put('b0',F.replace("CT",C),"new (&pEntry->tValue) Value_VV();")
put('b1',IN,"new (&pEntry->tValue) Value_VV();"); put('b2',IN,"pEntry->tValue = Value_VV();"); 
put('b3',IN,"pEntry->tValue = {};"); put('b4',IN.replace("struct Value_VV\n{\n    Inner_VV t;\n}","struct Value_VV : Inner_VV\n{\n}"),"new (&pEntry->tValue) Value_VV();")
put('b5',F.replace("CT",""),"new (&pEntry->tValue) Value_VV();\n    pEntry->tValue.p00 = nullptr;\n    pEntry->tValue.n08 = 0;\n    pEntry->tValue.b0C = false;")
put('b6',F.replace("CT",""),"memset(&pEntry->tValue, 0, sizeof(pEntry->tValue));\n    pEntry->tValue.p00 = nullptr;\n    pEntry->tValue.n08 = 0;\n    pEntry->tValue.b0C = false;")
