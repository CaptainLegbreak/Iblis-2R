using U64=unsigned long long;
class sub_0000000140772850{public:sub_0000000140772850();long long m_nValue;}; // 0x0000000140772850
extern const char g_0000000141645A60; // 0x0000000141645A60
extern const char g_0000000141668D30; // 0x0000000141668D30
struct Parent{U64 first,second;};
struct Base{const void*vptr;unsigned flags;Parent*owner;void*data;Parent*parent;int index;void*context;U64 parentValue;Base(Parent*p,void*c,Parent*o,void*d):vptr(&g_0000000141645A60),flags(0x80000000),owner(o),data(d),parent(p),index(-1),context(c),parentValue(p?p->second:0){}};
struct Tail{unsigned first;volatile U64 values[9];unsigned last;U64 count;void*data;sub_0000000140772850 members[2];volatile U64 final[4];Tail(int):first(0),last(0),count(0),data(const_cast<U64*>(final+2)),members{} {values[0]=0;values[1]=0;values[2]=0;values[3]=0;values[4]=0;values[5]=0;values[6]=0;values[7]=0;values[8]=0;final[0]=0;final[1]=0;final[2]=0;final[3]=0;}};
struct Owner:Base{Tail tail;Owner(Parent*p,void*c,Parent*o);};
// non-original: observed scalar zero groups use selected volatile data members to preserve the individual scalar initialization accesses; no fields or accesses added.
// non-original: explicit observed vtable addresses model base/derived construction phases. The comma initializer publishes the derived table before initializing the actual Tail subobject.
// 0x0000000140779580
Owner::Owner(Parent*p,void*c,Parent*o):Base(p,c,o,&tail),tail((vptr=&g_0000000141668D30,0)){tail.values[8]=0;}
