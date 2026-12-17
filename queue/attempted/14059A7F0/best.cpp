#include <utility>
struct Owned_14059A7F0;void sub_000000014090D6F0(Owned_14059A7F0*); // 0x14090D6F0
struct Pair_14059A7F0{unsigned long long a,b;};
struct Entry_14059A7F0{Pair_14059A7F0 pair;int n;unsigned char a,b;Owned_14059A7F0*p;Entry_14059A7F0(Entry_14059A7F0&&o):pair(o.pair),n(o.n),a(o.a),b(o.b),p(o.p){o.p=nullptr;}Entry_14059A7F0&operator=(Entry_14059A7F0&&o){pair=o.pair;n=o.n;a=o.a;b=o.b;auto next=o.p;o.p=nullptr;if(p)sub_000000014090D6F0(p);p=next;return *this;}~Entry_14059A7F0(){if(p)sub_000000014090D6F0(p);}};
struct Array_14059A7F0{char gap[0x38];Entry_14059A7F0*begin,*end;};
// non-original: inferred member layout and move-assignment lifecycle.
// 0x14059A7F0
void sub_000000014059A7F0(Array_14059A7F0*a,unsigned long long i){Entry_14059A7F0 temporary(std::move(a->end[-1]));a->begin[i]=std::move(temporary);a->end[-1].~Entry_14059A7F0();--a->end;}

