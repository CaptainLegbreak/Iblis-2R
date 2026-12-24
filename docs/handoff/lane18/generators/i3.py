from atom import *
v='140B927D0'
s=open(f'{W}{v}/b22.cpp').read()
i=s.index("    unsigned int nId = 0;\n")
h=s[:i]
C="tStore.sub_0000000140BCCCE0(pThis->tHolder.Get(), &tInfo)"
P="Store_140B927D0& tStore = pThis->pSession->tStore;\n"
I="Info_140B927D0 tInfo;\n"
w(v,'d0',h+f"    unsigned int nId = 0;\n    if (pThis->IsReady())\n    {{\n        {I}        {P}        if ({C})\n            nId = tInfo.nId;\n    }}\n    return nId;\n}}\n")
w(v,'d1',h+f"    if (pThis->IsReady())\n    {{\n        {I}        {P}        return {C} ? tInfo.nId : 0;\n    }}\n    return 0;\n}}\n")
w(v,'d2',h+f"    if (pThis->IsReady())\n    {{\n        {I}        {P}        if ({C})\n            return tInfo.nId;\n    }}\n    return 0;\n}}\n")
w(v,'d3',h+f"    unsigned int nId = 0;\n    if (pThis->IsReady())\n    {{\n        {I}        {P}        nId = {C} ? tInfo.nId : 0;\n    }}\n    return nId;\n}}\n")
