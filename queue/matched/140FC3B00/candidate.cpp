struct Layout_1047DD0{char prefix[0x14];unsigned kind;char gap18[8];unsigned count;char gap24[12];unsigned first;char gap34[12];unsigned second;};
template<unsigned N>static inline bool Valid_1047DD0(const Layout_1047DD0*p){unsigned first=p->first,second=p->second;unsigned x=first/N,y=second/N;return p->count==x && (!y||y==2*x) && x*N==first && y*N==second;}
// 0x0000000140FC3B00
bool sub_0000000140FC3B00(const Layout_1047DD0*p){switch(p->kind){case 1:return Valid_1047DD0<1>(p);case 2:return Valid_1047DD0<2>(p);case 3:return Valid_1047DD0<3>(p);case 4:return Valid_1047DD0<4>(p);default:return false;}}
