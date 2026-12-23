import itertools,sys; sys.path.insert(0,'/root/s/tx'); import ea2,ea
B=ea2.B; L0=ea2.L0; D0=ea2.D0
H='__forceinline const char* Data_140EA60C0(const SharedText_140EA60C0* p)\n{\n    %s\n}\n\n'
IN={'n':'const char* s = p->aNear;\n        if (p->nLength < 0)\n            s = *(const char* const*)s;\n        ','i':'const char* s = p->aNear;\n        if (!(p->nLength >= 0))\n            s = p->pFar;\n        ','t':'const char* s = p->nLength < 0 ? p->pFar : p->aNear;\n        ','u':'const char* s = p->nLength >= 0 ? p->aNear : p->pFar;\n        ','w':'const char* s;\n        if (p->nLength < 0)\n            s = p->pFar;\n        else\n            s = p->aNear;\n        ','v':'const char* const* s = &p->pFar;\n        if (p->nLength >= 0)\n            s = (const char* const*)&s;\n        '}
OUT={'x':'const char* x = nullptr;\n    if (p)\n    {\n        %sx = s;\n    }\n    return x;','r':'if (p)\n    {\n        %sreturn s;\n    }\n    return nullptr;','R':'if (!p)\n        return nullptr;\n    {\n        %sreturn s;\n    }','e':'const char* x;\n    if (p)\n    {\n        %sx = s;\n    }\n    else\n        x = nullptr;\n    return x;'}
LH='__forceinline unsigned int Length_140EA60C0(const SharedText_140EA60C0* p)\n{\n    %s\n}\n'
LE={'0':'return p ? p->nLength & 0x3FFFFFFF : 0;','1':'return !p ? 0 : p->nLength & 0x3FFFFFFF;','2':'if (!p)\n        return 0;\n    return p->nLength & 0x3FFFFFFF;','3':'unsigned int n = 0;\n    if (p)\n        n = p->nLength & 0x3FFFFFFF;\n    return n;','4':'if (p)\n        return p->nLength & 0x3FFFFFFF;\n    return 0;','5':'const int n = p ? p->nLength : 0;\n    return n & 0x3FFFFFFF;','6':'unsigned int n = p ? p->nLength : 0;\n    n &= 0x3FFFFFFF;\n    return n;','7':'return p ? p->nLength % 0x40000000u : 0;','8':'return p ? (unsigned int)p->nLength << 2 >> 2 : 0;'}
def gen():
    for i,o,l,t in itertools.product('nituw',OUT,LE,'bc'):
        s=B.replace(D0,H%(OUT[o]%IN[i])).replace(L0,LH%LE[l]).replace(ea2.FT,ea2.TT[t])
        yield i+o+l+t,s
