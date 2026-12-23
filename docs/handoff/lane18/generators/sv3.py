from atom import w,W
import itertools,re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
for v in '1412B12A0 1412C13B0 1412AD3D0 1412B7240 1412C0FA0 1412B5780 1412B24A0'.split():
  s=open(f'{W}{v}/a0.cpp').read()
  i=s.index("    template <unsigned long long N>"); j=s.index("\n};\n",i)+1; C=s[i:j]
  T=re.search(r"Service_\w+ tService\((0x\w+), (g_\w+)\);",s); H,G=T[1],T[2]
  S0=f'''    __forceinline Service_{v}(unsigned int hash, const char* pText, Param2_140069E00 tLength)
    {{
        nHash = hash;
        sub_0000000140069E00((String_140035890*)&tName, pText, tLength);
    }}
'''
  S1=f'''    __forceinline Service_{v}(unsigned int hash, const char* pText, Param2_140069E00 tLength) : nHash(hash)
    {{
        sub_0000000140069E00((String_140035890*)&tName, pText, tLength);
    }}
'''
  V=f'''struct Name_{v}
{{
    const char* pText;
    Param2_140069E00 tLength;

    template <unsigned long long N>
    __forceinline Name_{v}(const char (&aText)[N]) : pText(aText) {{ tLength.value = aText[0] ? N - 1 : 0; }}
}};
'''
  S2=f'''    __forceinline Service_{v}(unsigned int hash, const Name_{v}& tText)
    {{
        nHash = hash;
        sub_0000000140069E00((String_140035890*)&tName, tText.pText, tText.tLength);
    }}
'''
  S3=S2.replace("(unsigned int hash, const Name_%s& tText)\n    {\n        nHash = hash;"%v,"(unsigned int hash, Name_%s tText) : nHash(hash)\n    {"%v)
  S4=f'''    __forceinline Service_{v}() {{}}
'''
  call=T[0]
  n=0
  O=[(S0,"",f"Param2_140069E00 tLength = {{ {G}[0] ? sizeof({G}) - 1 : 0 }};\n    Service_{v} tService({H}, {G}, tLength);"),(S1,"",f"Param2_140069E00 tLength = {{ {G}[0] ? sizeof({G}) - 1 : 0 }};\n    Service_{v} tService({H}, {G}, tLength);"),(S2,V,call),(S3,V,call),
  (S4,"",f"Service_{v} tService;\n    tService.nHash = {H};\n    Param2_140069E00 tLength = {{ {G}[0] ? sizeof({G}) - 1 : 0 }};\n    sub_0000000140069E00((String_140035890*)&tService.tName, {G}, tLength);")]
  STR="pData = aBuffer; nCapacity = 15; bLocal = 1; nSize = 0; pData[0] = 0;"; MP="nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f;"
  assert STR in s and MP in s
  SV=[STR,"pData = aBuffer; nSize = 0; nCapacity = 15; bLocal = 1; aBuffer[0] = 0;","nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0;"]
  for (ct,vw,ca),sv in itertools.product(O,SV):
      t=rep(rep(s[:i]+ct+s[j:],call,ca),STR,sv)
      t=t.replace(f"struct Service_{v}\n",vw+f"struct Service_{v}\n")
      w(v,f'b{n:02d}',t); n+=1
