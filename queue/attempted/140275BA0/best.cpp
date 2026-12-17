struct D2UnitStrc{int dwUnitType;int dwClassId;char pad8[0x1b5];unsigned char version;};
struct Record_140078690{char pad[0xcc];int rate;};
Record_140078690* sub_0000000140078690(unsigned char,int); // 0x0000000140078690
// Overflow-aware integer ratio, reconstructed from the observed two operand thresholds.
// 0x0000000140275BA0
int sub_0000000140275BA0(D2UnitStrc*u,int value){if(u&&u->dwUnitType==0){auto r=sub_0000000140078690(u->version,u->dwClassId);if(r){int rate=r->rate;if(value>0x100000){if((static_cast<unsigned>(value)&~15u)>=1600)return static_cast<int>((static_cast<unsigned>(value)/100)*rate);wideProduct:return (static_cast<long long>(rate)*value)/100;}if(rate>0x10000){if((rate&~15)<1600)goto wideProduct;return static_cast<unsigned>((rate/100)*value);}return static_cast<unsigned>((rate*value)/100);}}return static_cast<unsigned>(value);}
