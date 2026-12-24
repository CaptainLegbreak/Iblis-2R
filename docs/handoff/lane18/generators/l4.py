from atom import *
v='140B93AC0'
for b in('b00KBALCG','b01KBALCG','b10KBALCG','b11KBALCG','b00KABLCG','b00CKABLG'):
    s=open(f'{W}{v}/{b}.cpp').read()
    D="    ~UnknownFields_140B93AC0();   // 0x0000000140A02FE0\n};\n"; assert D in s
    t=s.replace(D,D+'''// The same member in a message that only this function sees.
struct LocalFields_140B93AC0
{
    void* pFields;                          // 0x00

    LocalFields_140B93AC0() : pFields(nullptr) {}
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) ~LocalFields_140B93AC0();   // 0x0000000140A02FE0
};
''')
    a=t.index("struct Account_140B93AC0 :"); t=t[:a]+t[a:].replace("    UnknownFields_140B93AC0 tUnknown;","    LocalFields_140B93AC0 tUnknown;",1)
    w(v,'f'+b,t)
    # find not a helper of its own
    w(v,'g'+b,t.replace("        long long nIndex;\n        if (Find(nId, &nIndex, pGuard))","        long long nIndex;\n        const bool bFound = Find(nId, &nIndex, pGuard);\n        if (bFound)"))
