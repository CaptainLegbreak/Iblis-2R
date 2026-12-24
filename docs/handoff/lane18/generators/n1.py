from atom import w,W
v='14109C860'
N=open('/home/claude/iblis-2r/queue/matched/141081D20/candidate.cpp').read()
N=N[:N.index('struct Owner_141081D20')].replace('141081D20',v)
H=open('/home/claude/iblis-2r/queue/matched/1411A3C00/candidate.cpp').read()
A=H[H.index('struct IAllocator\n'):H.index('struct CallableInfo')]
P="__forceinline void* AllocFrom(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign)\n{\n    return pAllocator->Allocate(nSize, nAlign);\n}\n\n"
def mk(alloc,ini,own):
    return N+A+(P if 'AllocFrom' in alloc else '')+f'''struct Table_14109DCA0
{{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    {ini}
    static void* operator new(unsigned long long nBytes) noexcept {{ return {alloc}; }}
}};
struct Deleter_14109DCA0
{{
    void operator()(Table_14109DCA0* pTable) const;   // 0x000000014109DCA0
}};

// Owns the table; replacing it deletes the old one.
struct TablePtr_{v} : Deleter_14109DCA0
{{
    Table_14109DCA0* p;

    void Reset(Table_14109DCA0* pNew)
    {{
        Table_14109DCA0* pOld = p;
        p = pNew;
        if (pOld)
            (*this)(pOld);
    }}
}};

struct Owner_{v}
{{
    char aUnknown00[0x48];
    bool bReady;                            // 0x48
    char aUnknown49[0x230 - 0x49];
    {own}

    void sub_0000000{v}(int nChannel);
}};

// Takes back the five whisper callbacks from the channel with this id and starts over with an empty table.
// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(int nChannel)
{{
    bReady = false;
    Notify_{v}(nChannel, 0x3FE5849E80000001ull);
    Notify_{v}(nChannel, 0x3FE5849E80000002ull);
    Notify_{v}(nChannel, 0x3FE5849E80000003ull);
    Notify_{v}(nChannel, 0x3FE5849E80000004ull);
    Notify_{v}(nChannel, 0x3FE5849E80000005ull);
    tTable.Reset(new Table_14109DCA0);
}}
'''
O1=f'TablePtr_{v} tTable;               // 0x230'
n=0
for al in ('GetAllocator()->Allocate(nBytes, 0x10)','AllocFrom(GetAllocator(), nBytes, 0x10)'):
    for ini in ('Table_14109DCA0() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }','Table_14109DCA0() : nBuckets(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}'):
        t=mk(al,ini,O1); w(v,f'a{n}',t); n+=1; w(v,f'a{n}','// iblis: std:c++17\n'+t); n+=1
