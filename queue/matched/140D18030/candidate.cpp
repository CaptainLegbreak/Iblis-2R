struct sub_0000000140D17160_Item;
unsigned sub_0000000140D17160(sub_0000000140D17160_Item*,sub_0000000140D17160_Item*); // 0x0000000140D17160
inline bool Less(sub_0000000140D17160_Item* a,sub_0000000140D17160_Item* b){return static_cast<unsigned char>(sub_0000000140D17160(a,b))!=0;}
// 0x0000000140D18030
sub_0000000140D17160_Item* sub_0000000140D18030(sub_0000000140D17160_Item* a,sub_0000000140D17160_Item* b,sub_0000000140D17160_Item* c){if(Less(a,b)){if(Less(b,c))return b;if(Less(a,c))return c;return a;}if(Less(a,c))return a;if(Less(b,c))return c;return b;}
