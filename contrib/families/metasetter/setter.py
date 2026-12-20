# setter.py VA trycast_va member_off member_type  -> work/VA/candidate.cpp (EnTT meta_setter<Type, &Type::member>)
import sys
va,tc,off,mtype=sys.argv[1],sys.argv[2].upper(),int(sys.argv[3],16),sys.argv[4]
anyt=sys.argv[5] if len(sys.argv)>5 else 'Any_1405A46B0'
allow=sys.argv[6].upper() if len(sys.argv)>6 else '140548580'
allowt=sys.argv[7] if len(sys.argv)>7 else 'MetaAny_140548580'
cast=sys.argv[8].upper() if len(sys.argv)>8 else '140548CE0'
castt=sys.argv[9] if len(sys.argv)>9 else 'Any_140548CE0'
pad=('    char aUnknown00[%#x];\n'%off) if off else ''
allowdecl='' if allowt=='MetaAny_140548580' else 'struct %s;\n'%allowt
pre=''
if mtype=='Value16':
    pre='// A 16-byte value copied whole.\nstruct Value16\n{\n    float aValues[4];\n};\n\n'
if mtype=='Value12':
    pre='// A 12-byte value copied whole.\nstruct Value12\n{\n    float x, y, z;\n};\n\n'
if mtype=='Vector2':
    pre='// A two-float vector with a member-wise assignment.\nstruct Vector2\n{\n    float x, y;\n\n    Vector2& operator=(const Vector2& other)\n    {\n        x = other.x;\n        y = other.y;\n        return *this;\n    }\n};\n\n'
packon=packoff=''
castexpr='*static_cast<const %s*>(sub_0000000%s(reinterpret_cast<const %s*>(&tValue)))'%(mtype,cast,castt)
if mtype in ('Value12','Vector2','Vector2T'):
    assign='        const %s tCast = %s;\n        pClass->tMember = tCast;'%(mtype,castexpr)
else:
    assign='        pClass->tMember = %s;'%castexpr
if mtype=='Vector2T':
    pre='// A two-float vector.\nstruct Vector2T\n{\n    float x, y;\n};\n\n'
if mtype in ('long long','double') and off % 8:
    packon='#pragma pack(push, 4)\n'; packoff='#pragma pack(pop)\n'
src=f'''// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_140548580
{{
    const char* szData;
    unsigned long long nLength;
}};
struct TypeInfo_140548580
{{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548580 tName;     // 0x08
}};

struct MetaAny_140548580;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140548580
{{
    TypeInfo_140548580 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
}};

enum AnyOperation_140548580
{{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
}};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140548580
{{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline ~MetaAny_140548580()
    {{
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }}
}};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_{va}
{{
    MetaAny_140548580 tAny;
}};

struct {anyt};
const void* sub_0000000{tc}(const {anyt}* pAny);   // 0x0000000{tc}
{allowdecl}bool sub_0000000{allow}({allowt}* pAny);   // 0x0000000{allow}
struct {castt};
const void* sub_0000000{cast}(const {castt}* pAny);   // 0x0000000{cast}

{pre}// The class as this setter sees it: the member at {off:#x}.
{packon}struct Class_{va}
{{
{pad}    {mtype} tMember;
}};
{packoff}
// 0x0000000{va}
bool sub_0000000{va}(MetaHandle_{va} tInstance, MetaAny_140548580 tValue)
{{
    Class_{va}* pClass = (Class_{va}*)sub_0000000{tc}(reinterpret_cast<const {anyt}*>(&tInstance.tAny));
    if (pClass && sub_0000000{allow}(reinterpret_cast<{allowt}*>(&tValue)))
    {{
{assign}
        return true;
    }}
    return false;
}}
'''
open(f'work/{va}/candidate.cpp','w').write(src)
