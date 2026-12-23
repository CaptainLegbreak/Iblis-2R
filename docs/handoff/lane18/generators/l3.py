from atom import *
v='140C0E780'
for b in('b00KBALCG','b01KBALCG','b10KBALCG','b11KBALCG','b00KABLCG','b10KABLCG','b01KABLCG'):
    s=open(f'{W}{v}/{b}.cpp').read()
    D="    ~UnknownFields_140C0E780();"; assert D in s
    t=s.replace(D,"    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n    __declspec(noalias) ~UnknownFields_140C0E780();")
    w(v,'c'+b,t)
    w(v,'d'+b,t.replace("    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n    __declspec(noalias) Optional_140C516A0 sub","    Optional_140C516A0 sub"))
    assert "bool bFound = false;\n" in t
    # result through the account's own struct
    w(v,'e'+b,t.replace("*pAccount = tAccount.nId;\n            bFound = true;","bFound = true;\n            *pAccount = tAccount.nId;"))
