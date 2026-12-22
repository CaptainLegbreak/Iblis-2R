struct D2UnitStrc{int dwUnitType;int dwClassId;char pad8[0x1b5];unsigned char version;};
struct Record_140078690{char pad[0xc8];int rate;};
Record_140078690* sub_0000000140078690(unsigned char,int); // 0x0000000140078690
// Overflow-aware integer ratio, reconstructed from the observed two operand thresholds.
// non-original: explicit wide arithmetic helper models the overflow path shared by both thresholds.
inline long long WideRatio(long long rate,long long value){return rate*value/100;}
// 0x0000000140275AB0
int sub_0000000140275AB0(D2UnitStrc*u,int value){
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> int
    {if(u&&u->dwUnitType==0){auto r=sub_0000000140078690(u->version,u->dwClassId);if(r){int rate=r->rate;if(value>0x100000){if((static_cast<unsigned>(value)&~15u)<1600)return WideRatio(rate,value);return static_cast<int>((static_cast<unsigned>(value)/100)*rate);}if(rate>0x10000){if((rate&~15)<1600)return WideRatio(rate,value);return static_cast<unsigned>((rate/100)*value);}return static_cast<unsigned>((rate*value)/100);}return value;}return value*2;    }();
}
