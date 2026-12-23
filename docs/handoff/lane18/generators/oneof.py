from atom import w,W
B=open('/home/claude/iblis-2r/queue/matched/14128D720/candidate.cpp').read()
H=B[:B.index('// The message held by field 7')].replace('00000001417EEDF8','VTVT')
def mk(va,k,cases,vt,cls,un=0x18,oc=0x20):
    u=''.join(f'        Field{k}_{va}* pField{c};\n' if c==k else f'        Message_{va}* pField{c};\n' for c in cases)
    e=''.join(f'        kField{c} = {c},\n' for c in cases)
    sw=''.join(f"        case kField{c}:\n            delete {'(Message_%s*)'%va if c==k else ''}value_.pField{c};\n            break;\n" for c in cases)
    return H.replace('14128D720',va).replace('VTVT','0000000'+vt).replace('field 7',f'field {k}')+f'''// The message held by field {k}, built empty.
struct Field{k}_{va}
{{
{cls.replace('CLS',f'Field{k}_{va}').replace('VT',f'g_0000000{vt}')}}};

struct Owner_{va}
{{
    char unk00[0x{un:X}];
    union ValueUnion
    {{
{u}    }} value_;                           // 0x{un:X}
    unsigned int _oneof_case_[1];       // 0x{oc:X}

    enum ValueCase
    {{
{e}        VALUE_NOT_SET = 0,
    }};

    ValueCase value_case() const {{ return static_cast<ValueCase>(_oneof_case_[0]); }}
    bool has_field{k}() const {{ return value_case() == kField{k}; }}
    void set_has_field{k}() {{ _oneof_case_[0] = kField{k}; }}

    void clear_value()
    {{
        switch (value_case())
        {{
{sw}        case VALUE_NOT_SET:
            break;
        }}
    }}

    Field{k}_{va}* mutable_field{k}();
}};

// 0x0000000{va}
Field{k}_{va}* Owner_{va}::mutable_field{k}()
{{
    if (!has_field{k}())
    {{
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field{k}();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field{k}_{va}), 0x10);
        value_.pField{k} = pMemory ? new (pMemory) Field{k}_{va} : nullptr;
    }}
    return value_.pField{k};
}}
'''
A='''    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int dwHasBits;             // 0x10
    int nCachedSize;                    // 0x14
    void* pFirst;                       // 0x18
    struct List
    {
        void* pData;                    // 0x00
        int nUsed;                      // 0x08
        int nTotal;                     // 0x0C

        List() : pData(nullptr), nUsed(0), nTotal(0) {}
    } tList;                            // 0x20

    CLS() : pVtbl(VT), pUnknownFields(nullptr)
    {
        dwHasBits = 0;
        nCachedSize = 0;
        pFirst = nullptr;
    }
'''
D='''    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int dwHasBits;             // 0x10
    int nCachedSize;                    // 0x14
    void* pFirst;                       // 0x18
    bool bSecond;                       // 0x20
    char aUnknown21[0x30 - 0x21];
    unsigned int nCase;                 // 0x30

    CLS()
    {
        pVtbl = VT;
        pUnknownFields = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        bSecond = false;
        nCase = 0;
    }
'''
i=B.index('    const void* pVtbl; '); C7=B[i:B.index('};\n',B.index('nValue = 0;',i))].replace('Field7_14128D720','CLS').replace('g_00000001417EEDF8','VT')
E8=range(1,9)
w('14128D160','a0',mk('14128D160',1,E8,'1417EF0F0',A)); w('14128D250','a0',mk('14128D250',2,E8,'1417EECC8',A)); w('14128D340','a0',mk('14128D340',3,E8,'1417EEE90',A))
w('14128D540','a0',mk('14128D540',5,E8,'1417EF058',D)); w('14128DD80','a0',mk('14128DD80',7,range(3,9),'1417EEDF8',C7,0x28,0x30))
