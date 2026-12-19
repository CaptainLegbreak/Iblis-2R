
// non-original physical initialization view of observed packed scalar words. Each word is actual written storage; untouched gaps remain untouched. 0x3f800000 is the IEEE754 pair {1.f,0.f}, not code bytes. No padding is written or used.
#pragma pack(push,4)
// non-original scalar value boundary, carrying only the actual64 bits; ordinary assignments do not create observable accesses or added fields.
struct Word_887050{unsigned long long bits;Word_887050(){}Word_887050&operator=(unsigned long long value){bits=value;return *this;}};

struct State_140887050{
 float x,y,z,unitW,trailingZero;Word_887050 zero14[11];
 Word_887050 unit6C;Word_887050 zero74[11];Word_887050 unitCC;Word_887050 zeroD4[10];
 Word_887050 unit124,zero12C;unsigned int zero134;Word_887050 unit138;char untouched140[4];
 Word_887050 zero144[2];unsigned int zero154;Word_887050 unit158;Word_887050 zero160[5];unsigned int zero188;char untouched18C[4];
 Word_887050 zero190[4];char untouched1B0[16];Word_887050 tag1C0;State_140887050();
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






