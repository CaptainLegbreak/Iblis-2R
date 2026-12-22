// non-original: verified 0x140887050 kept in this unit (internal linkage, noinline) so the compiler knows which registers it leaves alone, as LTCG did.
namespace {

// non-original physical initialization view of observed packed scalar words. Each word is actual written storage; untouched gaps remain untouched. 0x3f800000 is the IEEE754 pair {1.f,0.f}, not code bytes. No padding is written or used.
#pragma pack(push,4)
// non-original scalar value boundary, carrying only the actual64 bits; ordinary assignments do not create observable accesses or added fields.
struct Word_887050{unsigned long long bits;Word_887050(){}Word_887050&operator=(unsigned long long value){bits=value;return *this;}};

struct State_140887050{
 float x,y,z,unitW,trailingZero;Word_887050 zero14[11];
 Word_887050 unit6C;Word_887050 zero74[11];Word_887050 unitCC;Word_887050 zeroD4[10];
 Word_887050 unit124,zero12C;unsigned int zero134;Word_887050 unit138;unsigned int untouched140;
 Word_887050 zero144[2];unsigned int zero154;Word_887050 unit158;Word_887050 zero160[5];unsigned int zero188;unsigned int untouched18C;
 Word_887050 zero190[4];unsigned long long untouched1B0[2];Word_887050 tag1C0;__declspec(noinline) State_140887050();
};
#pragma pack(pop)
static_assert(sizeof(State_140887050)==0x1c8,"minimal observed initialization view");
// non-original: the observed leading IEEE754 coefficients use actual float-value assignments; their five32-bit stores may merge into the observed scalar word stores. No padding or untouched bytes are cleared.
// Non-original scalar value assignments preserve actual fields without declaring volatile storage. All initialized members are written exactly once; ordinary constructor lifetimes begin before these writes.
// 0x0000000140887050
State_140887050::State_140887050(){x=0.f;y=0.f;z=0.f;unitW=1.f;trailingZero=0.f;auto p=this;
p->zero14[0]=0;p->zero14[1]=0;p->zero14[2]=0;p->zero14[3]=0;p->zero14[4]=0;p->zero14[5]=0;p->zero14[6]=0;p->zero14[7]=0;p->zero14[8]=0;p->zero14[9]=0;p->zero14[10]=0;
p->zero74[0]=0;p->zero74[1]=0;p->zero74[2]=0;p->zero74[3]=0;p->zero74[4]=0;p->zero74[5]=0;p->zero74[6]=0;p->zero74[7]=0;p->zero74[8]=0;p->zero74[9]=0;p->zero74[10]=0;
p->zeroD4[0]=0;p->zeroD4[1]=0;p->zeroD4[2]=0;p->zeroD4[3]=0;p->zeroD4[4]=0;p->zeroD4[5]=0;p->zeroD4[6]=0;p->zeroD4[7]=0;p->zeroD4[8]=0;p->zeroD4[9]=0;
p->zero12C=0;p->zero134=0;p->zero144[0]=0;p->zero144[1]=0;p->zero154=0;
p->zero160[0]=0;p->zero160[1]=0;p->zero160[2]=0;p->zero160[3]=0;p->zero160[4]=0;
p->zero188=0;p->zero190[0]=0;p->zero190[1]=0;p->zero190[2]=0;p->zero190[3]=0;
p->unit6C=0x3f800000ULL;p->unitCC=0x3f800000ULL;p->unit124=0x3f800000ULL;p->unit138=0x3f800000ULL;p->unit158=0x3f800000ULL;p->tag1C0=1;}
}

// String with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_140237810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    unsigned long long nBuffer0;             // 0x18
    unsigned long long nBuffer1;             // 0x20
};
// iblis: differs the capacity's top bit is read as the sign and the buffer as two words; layout is the same
struct StringView_140237810
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408DACB0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408DACB0

// The local that holds the name: the frame has 0x30 more bytes behind the string that nothing touches. Whose they are is not known.
struct NameBuffer_140967AB0 : String_140237810
{
    char aRest[0x30];                       // 0x28
};

struct Filter_140967AB0
{
    char aPad000[0x170];
    unsigned int nMask;                     // 0x170
    char aPad174[0x178 - 0x174];
    bool bMaskOn;                           // 0x178
};

struct Layer_140967AB0
{
    char aPad00[0x20];
    unsigned int nMask;                     // 0x20
};

struct Item_140967AB0
{
    void* pArg00;                           // 0x00
    Layer_140967AB0* pLayer;                // 0x08
    void* pData;                            // 0x10
    const StringView_140237810* pName;      // 0x18
    int nIndex;                             // 0x20
};

struct Visitor_140967AB0
{
    Filter_140967AB0* pFilter;              // 0x00
    void* pUnknown08;                       // 0x08
    void* pArg10;                           // 0x10
    void** ppArg18;                         // 0x18
    void* pArg20;                           // 0x20
    void* pArg28;                           // 0x28
};

// Builds the item's name and a fresh state, passes the item on when its layer passes the filter's mask, then frees the name.
// 0x0000000140967AB0
__declspec(safebuffers) void sub_0000000140967AB0(Visitor_140967AB0* pThis, const Item_140967AB0* pItem)
{
    Layer_140967AB0* pLayer = pItem->pLayer;
    void* pData = pItem->pData;
    NameBuffer_140967AB0 tName;
    sub_0000000140237810(&tName, pItem->pName);
    int nIndex = pItem->nIndex;
    State_140887050 tState;
    *reinterpret_cast<float*>(&tState.unit138) = 1.0f;
    Filter_140967AB0* pFilter = pThis->pFilter;
    unsigned int nMask = pFilter->bMaskOn ? pFilter->nMask : 0;
    if (pLayer->nMask & nMask)
        sub_00000001408DACB0(pData, pThis->pArg10, *pThis->ppArg18, nIndex, pData, pLayer, &tState, pLayer, pThis->pArg20, pThis->pArg28, 1);
    if (tName.nCapacity >= 0)
    {
        char* pName = tName.pData;
        sub_0000000140BB4BD0()->Free(pName);
    }
}
