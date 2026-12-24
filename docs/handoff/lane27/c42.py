exec(open('docs/handoff/lane27/base.py').read())
import re,os
g=lambda v,f: open(f'work/{v}/{f}.cpp').read()
v='1404A2E40'; s=g(v,'a')
P='    Owner_1404A2E40* const pOwner = reinterpret_cast<Owner_1404A2E40*>(reinterpret_cast<char*>(this) - 8);\n'
s=S(s,(P,''),('    if (nState != 3)\n        return;\n','    if (nState != 3)\n        return;\n'+P))
out(v,s,'final')
# operator[] on the RB map
for v,extra in (('1412C5FA0','    void* p28;                              // 0x28\n    void* p30;                              // 0x30\n'),('141462DF0','    void* p28;                              // 0x28\n')):
    s=g('140C98990','n1')
    val='struct Value_140C98990\n{\n'+extra.replace('p28; ','p00; ').replace('// 0x28','// 0x00').replace('p30; ','p08; ').replace('// 0x30','// 0x08')+'};\n'
    s=S(s,('struct MapNode_140C98990\n{',val+'struct MapNode_140C98990\n{'),
     ('    alignas(8) unsigned char nKey;          // 0x20\n','    U64 nKey;                               // 0x20\n    Value_140C98990 tValue;                 // 0x28\n'),
     ('InsertResult_140C98990 Insert(const','Value_140C98990* Get(const'),('InsertResult_140C98990 Map_140C98990::Insert(const','Value_140C98990* Map_140C98990::Get(const'),
     ('        const unsigned char nKey = *pValue;\n        unsigned char nNodeKey;\n','        const U64 nKey = *pValue;\n        U64 nNodeKey;\n'),
     ('        pNew->nKey = *pValue;\n','        pNew->nKey = *pValue;\n        pNew->tValue = Value_140C98990();\n'),
     ('        return InsertResult_140C98990(pNew, true);','        return &pNew->tValue;'),('    return InsertResult_140C98990(pExisting, false);','    return &pExisting->tValue;'))
    s=s.replace('const unsigned char* pValue','const U64* pValue').replace('pValue','pKey')
    s=re.sub(r'// Adds a node for the byte.*','// The value for a key; a key that is not there gets a node with an empty value.',s)
    out(v,s.replace('140C98990',v),'a')
# 1402C4900
v='1402C4900'; s=rd('1405AC970')
s=S(s,('    __m128 aValues[5];                      // 0x00\n','    int nValue;                             // 0x00\n'),('80-byte records','numbers'),('#include <xmmintrin.h>\n',''))
out(v,s.replace('1405AC970',v),'a')
v='140E64C50'; s=rd('140E6CEA0')
i=s.index('    __forceinline unsigned int GetMode()')
s=s[:i]+'''    int nSamples;                           // 0x40
    char pad44[4];
    int nTopology;                          // 0x48
    char pad4C[4];
    unsigned char bWide : 1;                // 0x50 bit 0
    __forceinline unsigned int GetMode() const
    {
        unsigned int nMode = 3;
        if (bBlend)
            nMode = bAdditive ? 0x73 : 0x13;
        if (bWriteRed)
            nMode |= 4;
        if (bWriteGreen)
            nMode |= 8;
        return nMode;
    }
    __forceinline unsigned int GetLayout() const
    {
        unsigned int nLayout = (bWide ? 1 : 0) * 0x800 + 0xC00;
        switch (nTopology)
        {
        case 2:
        case 3:
        case 4:
            nLayout |= 0x4000;
            break;
        case 5:
            nLayout |= 0xE000;
            break;
        default:
            nLayout |= 0x2000;
            break;
        }
        return nLayout;
    }
    bool IsSame(const State_140E6CEA0& tOther, const int& nPass) const;
};
// 0x0000000140E6CEA0
bool State_140E6CEA0::IsSame(const State_140E6CEA0& tOther, const int& nPass) const
{
    if (tOther.bFirst != bFirst || tOther.bSecond != bSecond)
        return false;
    if (nCompare != tOther.nCompare || nDepth != tOther.nDepth || fBias != tOther.fBias)
        return false;
    if (nSlots != tOther.nSlots)
        return false;
    { unsigned int i = 0; if ( i < nSlots) do
    {
        if (!(tOther.pSlots[i] == pSlots[i]))
            return false;
         ++i;
    } while ( i < nSlots); }
    if (nPass == 0)
    {
        if (GetMode() != tOther.GetMode())
            return false;
    }
    else
    {
        if ((nTopology == 4) != (tOther.nTopology == 4))
            return false;
        if (GetLayout() != tOther.GetLayout())
            return false;
    }
    return true;
}
'''
s=s.replace('    char pad30[0x10];\n    int nSamples;                           // 0x40\n    int nSamples;','    char pad30[0x10];\n    int nSamples;',1)
out(v,s.replace('140E6CEA0',v),'a')
v='1400F64D0'; s=rd('1400FF030')
j=s.index('// Full primary Missile3417')
s=s[:j]+'''__forceinline void ResetElapsed(Object140107760*u){if(!u||UnitType(u)!=3)return;auto d=u->data;if(!d)return;d->elapsed=d->total-(int)ceilf(d->current/40.0f);}
// Starts a missile of the given kind at the unit when its path has been entered.
// 0x00000001400F64D0
void sub_00000001400F64D0(Object140107760* u, int nMissile, int nUnused, int bLocal)
{
    if (!Entered(Dynamic(u)))
        return;
    D2MissileStrc p = {};
    p.flags = bLocal > 0 ? 13 : 5;
    p.owner = Owner(u);
    p.origin = reinterpret_cast<D2UnitStrc*>(u);
    p.missile = nMissile;
    p.x = X(u);
    p.y = Y(u);
    p.skill = Skill(u);
    p.level = Level(u);
    p.loops = 0;
    p.castId = Extra(u);
    sub_0000000140110210(&p, 0);
    ResetElapsed(u);
}
'''
out(v,s,'a')
