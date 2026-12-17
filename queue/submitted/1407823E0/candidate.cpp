bool sub_00000001407814B0(const long long&,const long long&); // 0x00000001407814B0
// Inferred signed64 median-of-three reference selection; generic source identity not established.
// 0x00000001407823E0
const long long& sub_00000001407823E0(const long long& a,const long long& b,const long long& c){if(sub_00000001407814B0(a,b)){if(sub_00000001407814B0(b,c))return b;if(sub_00000001407814B0(a,c))return c;return a;}if(sub_00000001407814B0(a,c))return a;if(sub_00000001407814B0(b,c))return c;return b;}
