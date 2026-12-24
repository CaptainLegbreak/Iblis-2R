struct sub_0000000140C94720_Item;
unsigned sub_0000000140C94720(sub_0000000140C94720_Item*,sub_0000000140C94720_Item*); // 0x0000000140C94720
inline bool Less(sub_0000000140C94720_Item* a,sub_0000000140C94720_Item* b){return static_cast<unsigned char>(sub_0000000140C94720(a,b))!=0;}
// 0x0000000140C955F0
sub_0000000140C94720_Item* sub_0000000140C955F0(sub_0000000140C94720_Item* a,sub_0000000140C94720_Item* b,sub_0000000140C94720_Item* c){if(Less(a,b)){if(Less(b,c))return b;if(Less(a,c))return c;return a;}if(Less(a,c))return a;if(Less(b,c))return c;return b;}
