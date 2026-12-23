import k4
from atom import *
v=k4.v
import re
n=0
FI="nCachedSize(0), nId(0), nKind(0), nLimit(0)"
def fix(s,fi):
    s=s.replace("    unsigned int aFields[3];                // 0x18  the id, the kind and the limit\n","    unsigned int nId;                       // 0x18\n    unsigned int nKind;                     // 0x1C\n    unsigned int nLimit;                    // 0x20\n")
    s=s.replace("    void Add(const char*","    __forceinline void Add(const char*")
    if fi: s=s.replace("nCachedSize(0)\n",FI+"\n")
    return s
T="nId = 0; nKind = 0; nLimit = 0; "
for a,(sett,fi) in enumerate(((k4.Z,1),(T+k4.Z,0),(k4.Z+" "+T.strip(),0),(k4.Z+" memset(&nCachedSize, 0, 16);",0))):
    for na in(0,1):
        w(v,f'b{a}{na}',fix(k4.build(sett,1,na,k4.L1,k4.SZ,k4.B),fi))
