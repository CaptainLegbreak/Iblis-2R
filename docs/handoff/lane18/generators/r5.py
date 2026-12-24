from atom import w
from r3 import mk
v='1400EDBA0'
m="// Sets the bytes of one component,"
KD="// non-original: an unread argument that the image still stores.\nstruct Unread_1400EDBA0\n{\n    unsigned long long n;\n};\n"
for q in('01010','11010'):
    s=mk(*map(int,q)); s=s.replace(m,KD+m).replace("void* pUnused","Unread_1400EDBA0 tUnread")
    a="{\n    const unsigned long long nKey ="
    assert a in s
    w(v,f'e{q[0]}0',s.replace(a,"{\n    Unread_1400EDBA0 tCopy = tUnread;\n    const unsigned long long nKey ="))
    w(v,f'e{q[0]}1',s.replace("IdObjectMap_1400DD120& tMap, Unread","IdObjectMap_1400DD120* pMap, Unread").replace(a,"{\n    IdObjectMap_1400DD120& tMap = *pMap;\n    Unread_1400EDBA0 tCopy = tUnread;\n    const unsigned long long nKey ="))
    # union slot
    u=mk(*map(int,q)); X=v
    u=u.replace(m,f"// non-original: the unread second argument, whose place the new component's owner takes.\nunion Slot_{X}\n{{\n    unsigned long long nUnread;\n    Owned_1400DD120 tOwned;\n    Slot_{X}() {{}}\n    ~Slot_{X}() {{}}\n}};\n"+m).replace("void* pUnused",f"Slot_{X} tSlot")
    e=f"        tMap.Emplace(nKey, Owned_1400DD120(new (16) Buffer_{X}()));\n"; assert e in u
    w(v,f'e{q[0]}2',u.replace(e,f"        new (&tSlot) Owned_1400DD120(new (16) Buffer_{X}());\n        tMap.Emplace(nKey, static_cast<Owned_1400DD120&&>(tSlot.tOwned));\n        tSlot.tOwned.~Owned_1400DD120();\n").replace("struct Buffer_1405E7EA0;","inline void* operator new(unsigned long long, void* p) { return p; }\nstruct Buffer_1405E7EA0;",1))
