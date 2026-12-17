using U64=unsigned long long;
class sub_00000001407E3970{public:sub_00000001407E3970();long long m_nValue;}; // 0x00000001407E3970
extern const char g_00000001417320E0; // 0x00000001417320E0
extern const char g_0000000141755E90; // 0x0000000141755E90
struct Parent{U64 first,second;};
struct Base{const void*vptr;unsigned flags;Parent*owner;void*data;Parent*parent;int index;void*context;U64 parentValue;Base(Parent*p,void*c,Parent*o,void*d):vptr(&g_00000001417320E0),flags(0x80000000),owner(o),data(d),parent(p),index(-1),context(c),parentValue(p?p->second:0){}};
struct Tail{unsigned first;volatile U64 values[9];unsigned last;U64 count;void*data;sub_00000001407E3970 members[2];volatile U64 final[4];Tail(int):first(0),last(0),count(0),data(const_cast<U64*>(final+2)),members{} {values[0]=0;values[1]=0;values[2]=0;values[3]=0;values[4]=0;values[5]=0;values[6]=0;values[7]=0;values[8]=0;final[0]=0;final[1]=0;final[2]=0;final[3]=0;}};
struct Owner:Base{Tail tail;Owner(Parent*p,void*c,Parent*o);};
// non-original: observed scalar zero groups use selected volatile data members to preserve the individual scalar initialization accesses; no fields or accesses added.
// non-original: explicit observed vtable addresses model base/derived construction phases. The comma initializer publishes the derived table before initializing the actual Tail subobject.
// 0x00000001407EA6A0
Owner::Owner(Parent*p,void*c,Parent*o):Base(p,c,o,&tail),tail((vptr=&g_0000000141755E90,0)){tail.values[8]=0;}
