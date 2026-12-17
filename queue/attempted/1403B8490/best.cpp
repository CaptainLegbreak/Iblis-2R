struct Unit{char pad[8];unsigned id;};struct Entry{Unit*unit;unsigned score;};inline unsigned Id(Unit*u){if(!u)return ~0u;return u->id;}inline bool Less(const Entry&a,const Entry&b){const unsigned&left=a.score;const unsigned&right=b.score;return left<right||(left==right&&Id(a.unit)<Id(b.unit));}
// 0x00000001403B8490
const Entry* sub_00000001403B8490(const Entry*a,const Entry*b,const Entry*c){if(Less(*a,*b)){if(Less(*b,*c))return b;if(Less(*a,*c))return c;return a;}if(Less(*a,*c))return a;if(Less(*b,*c))return c;return b;}
