bool sub_0000000140713D60(const long long&,const long long&); // 0x0000000140713D60
// Inferred signed64 median-of-three reference selection; generic source identity not established.
// 0x0000000140714C90
const long long& sub_0000000140714C90(const long long& a,const long long& b,const long long& c){if(sub_0000000140713D60(a,b)){if(sub_0000000140713D60(b,c))return b;if(sub_0000000140713D60(a,c))return c;return a;}if(sub_0000000140713D60(a,c))return a;if(sub_0000000140713D60(b,c))return c;return b;}
