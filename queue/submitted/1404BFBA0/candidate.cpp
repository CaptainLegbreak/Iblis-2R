#include "D2Assert.h"
using U64=unsigned long long;
struct Seed{unsigned low,high;};struct Unit{char prefix[0x28];Seed seed;};
inline Seed*SeedFor(Unit*u){D2_ASSERT(u);return &u->seed;}
inline U64 Roll(Seed*seed){U64 value=U64(seed->low)*0x6ac690c5ull+seed->high;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return value;}
inline unsigned Limited(Seed*seed,int count){if(count<=0)return 0;if((count-1)&count)return(unsigned)Roll(seed)%(unsigned)count;return(unsigned)(Roll(seed)&(count-1));}
// non-original physical reserved second register slot is unused by native; Unit is third R8 argument. Sum/cumulative use explicit32-bit wrap then signed comparisons as native.
// 0x1404BFBA0
int sub_00000001404BFBA0(const unsigned*weights,void*reserved,Unit*u){unsigned sum=0;for(unsigned i=0;i<16;++i)sum+=weights[i];int chosen=(int)Limited(SeedFor(u),(int)sum);unsigned cumulative=0;auto current=weights;for(int i=0;i<16;++current,++i){cumulative+=*current;if(chosen<(int)cumulative)return i;}return 1;}

