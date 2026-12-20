# setter.py VA trycast_va member_off member_type  -> work/VA/candidate.cpp (EnTT meta_setter<Type, &Type::member>)
import sys
va,tc,off,mtype=sys.argv[1],sys.argv[2].upper(),int(sys.argv[3],16),sys.argv[4]
anyt=sys.argv[5] if len(sys.argv)>5 else 'Any_1405A46B0'
pad=('    char aUnknown00[%#x];\n'%off) if off else ''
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
bool sub_0000000140548580(MetaAny_140548580* pAny);   // 0x0000000140548580
struct Any_140548CE0;
const void* sub_0000000140548CE0(const Any_140548CE0* pAny);   // 0x0000000140548CE0

// The class as this setter sees it: the member at {off:#x}.
struct Class_{va}
{{
{pad}    {mtype} tMember;
}};

// 0x0000000{va}
bool sub_0000000{va}(MetaHandle_{va} tInstance, MetaAny_140548580 tValue)
{{
    Class_{va}* pClass = (Class_{va}*)sub_0000000{tc}(reinterpret_cast<const {anyt}*>(&tInstance.tAny));
    if (pClass && sub_0000000140548580(&tValue))
    {{
        pClass->tMember = *static_cast<const {mtype}*>(sub_0000000140548CE0(reinterpret_cast<const Any_140548CE0*>(&tValue)));
        return true;
    }}
    return false;
}}
'''
open(f'work/{va}/candidate.cpp','w').write(src)
