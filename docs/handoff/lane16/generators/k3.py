import itertools,sys; sys.path.insert(0,'/root/s/tx'); import k1
def gen():
    S=dict(k1.g88())['00']; i=S.index('// Puts the paths of a thing'); H=S[:i]
    A='    Fix_140F88940(pNamed->t68);\n    Fix_140F88940(pNamed->tA0);\n    Fix_140F88940(pNamed->t70);\n    Fix_140F88940(pNamed->t80);\n    Fix_140F88940(pNamed->t90);\n'
    C='// Puts the paths of a thing in order, each in place.\n// 0x0000000140F88940\nbool sub_0000000140F88940(Named_140F88940* pNamed)\n{\n'
    FL='    pNamed->nFlags &= ~8;\n'
    yield 'a','%s__forceinline bool FixAll_140F88940(Named_140F88940* pNamed)\n{\n%s    return true;\n}\n\n%s%s    return FixAll_140F88940(pNamed);\n}\n'%(H,A,C,FL)
    yield 'b','%s__forceinline void FixAll_140F88940(Named_140F88940* pNamed)\n{\n%s}\n\n%s%s    FixAll_140F88940(pNamed);\n    return true;\n}\n'%(H,A,C,FL)
    yield 'c','%s__forceinline void FixAll_140F88940(Named_140F88940& tNamed)\n{\n%s}\n\n%s%s    FixAll_140F88940(*pNamed);\n    return true;\n}\n'%(H,A.replace('pNamed->','tNamed.'),C,FL)
    yield 'd','%s__forceinline void Clear_140F88940(Named_140F88940* pNamed)\n{\n%s}\n\n%s    Clear_140F88940(pNamed);\n%s    return true;\n}\n'%(H,FL,C,A)
    yield 'e','%s__forceinline bool Clear_140F88940(Named_140F88940* pNamed)\n{\n%s    return true;\n}\n\n%s    if (!Clear_140F88940(pNamed))\n        return false;\n%s    return true;\n}\n'%(H,FL,C,A)
    yield 'f','%s%s%s%s    return true;\n}\n'%(H,C,FL.replace('pNamed->nFlags &= ~8','unsigned short& nFlags = pNamed->nFlags;\n    nFlags &= ~8'),A)
    yield 'g','%s%s%s    Named_140F88940* pSame = pNamed;\n%s    return true;\n}\n'%(H,C,FL,A.replace('pNamed->','pSame->'))
    T='    Text_140F88940* aTexts[] = { &pNamed->t68, &pNamed->tA0, &pNamed->t70, &pNamed->t80, &pNamed->t90 };\n    for (Text_140F88940* p : aTexts)\n        Fix_140F88940(*p);\n'
    yield 'h','%s%s%s%s    return true;\n}\n'%(H,C,FL,T)
    # bit field flags
    B=H.replace('    unsigned short nFlags;                  // 0x14\n','    unsigned short nLow : 3;                // 0x14\n    unsigned short bRaw : 1;\n    unsigned short nHigh : 12;\n')
    yield 'i','%s%s    pNamed->bRaw = 0;\n%s    return true;\n}\n'%(B,C,A)
    yield 'j','%s%s    pNamed->bRaw = false;\n%s    return true;\n}\n'%(B.replace('unsigned short bRaw : 1','unsigned short bRaw : 1'),C,A)
    U=H.replace('    unsigned short nFlags;                  // 0x14\n','    struct Flags { unsigned short n; __forceinline void Set(unsigned short b, bool bOn) { if (bOn) n |= b; else n &= ~b; } __forceinline Flags& operator&=(unsigned short b) { n &= b; return *this; } } nFlags;   // 0x14\n')
    yield 'k','%s%s    pNamed->nFlags.Set(8, false);\n%s    return true;\n}\n'%(U,C,A)
    yield 'l','%s%s    pNamed->nFlags &= (unsigned short)~8;\n%s    return true;\n}\n'%(U,C,A)
