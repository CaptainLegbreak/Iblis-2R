from atom import *
import itertools
v='140C00D70'
G="    const Identity_140C00D70* Get() const { return pIdentity ? pIdentity : default_instance_->pIdentity; }"
Gs=[G,
"    const Identity_140C00D70* Get() const\n    {\n        const Identity_140C00D70* p = pIdentity;\n        if (!p)\n            p = default_instance_->pIdentity;\n        return p;\n    }",
"    const Identity_140C00D70* Get() const\n    {\n        const Identity_140C00D70* p = pIdentity;\n        return p != nullptr ? p : default_instance_->pIdentity;\n    }",
"    const Identity_140C00D70& Ref() const { return pIdentity ? *pIdentity : *default_instance_->pIdentity; }\n    const Identity_140C00D70* Get() const { return &Ref(); }",
"    const Identity_140C00D70* Get() const\n    {\n        if (pIdentity)\n            return pIdentity;\n        return default_instance_->pIdentity;\n    }"]
n=0
for b in('cp2a','cp1a','bp2a'):
    s=open(f'{W}{v}/{b}.cpp').read(); assert G in s
    for gi,g in enumerate(Gs):
        t=s.replace(G,g)
        w(v,f'd{b}{gi}',t)
        a="tStore.sub_0000000140C48110(pManager->tHolder.Get(), &tInfo);" if '1a' in b else "pStore->sub_0000000140C48110(pManager->tHolder.Get(), &tInfo);"
        if '1a' in b: a="pSession->"+a
        assert a in t
        w(v,f'e{b}{gi}',t.replace(a,"const Identity_140C00D70* pIdentity = pManager->tHolder.Get();\n        "+a.replace("pManager->tHolder.Get()","pIdentity")))
        # early return
        w(v,f'f{b}{gi}',t.replace("Info_140C00D70 sub_0000000140C00D70()\n{\n    Manager_140C00D70* pManager = (Manager_140C00D70*)sub_0000000140C062C0();\n    Info_140C00D70 tInfo;","Info_140C00D70 sub_0000000140C00D70()\n{\n    const Manager_140C00D70& tManager = *(const Manager_140C00D70*)sub_0000000140C062C0();\n    const Manager_140C00D70* pManager = &tManager;\n    Info_140C00D70 tInfo;"))
