#include <new>
#include <memory>
struct Pair{float first,second;};struct Record{Pair pair;unsigned last;};
struct Array{Record*data;unsigned long long size,capacity;Array& sub_000000014027DF50(const Array&); // 0x000000014027DF50
};
struct Block2C7BF0{char data[0x60];};
void sub_000000014027F010(Block2C7BF0*,const Block2C7BF0*); // 0x000000014027F010

// Non-original physical record model preserves only observed scalar fields and live member offsets; opaque gaps are not assigned.
struct Element2C7BF0{int a,b,c,d,e,f,g,h,i,pad;Block2C7BF0 block;int j,k;Array array;char gap[0x28];int l,m,n,o;
 void Assign(const Element2C7BF0& s){a=s.a;b=s.b;c=s.c;d=s.d;e=s.e;f=s.f;g=s.g;h=s.h;i=s.i;sub_000000014027F010(&block,&s.block);j=s.j;k=s.k;array.sub_000000014027DF50(s.array);l=s.l;m=s.m;n=s.n;o=s.o;}
};
// 0x000000014027E7E0
Element2C7BF0* sub_000000014027E7E0(const Element2C7BF0* first,const Element2C7BF0* last,Element2C7BF0* out){for(;first!=last;++first,++out)out->Assign(*first);return out;}




