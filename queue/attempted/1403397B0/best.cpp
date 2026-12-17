#include <new>
struct Text{char* data;unsigned long long size,capacity;char local[24];Text():data(local),size(0),capacity(0x8000000000000005ull){};};
void sub_000000014024D5D0(Text*,const Text*); // 0x000000014024D5D0
struct Record{int key;Text text;int value;Record(const Record& other):key(other.key),text(){sub_000000014024D5D0(&text,&other.text);value=other.value;}};
// Inferred 64-byte record and 48-byte small text construction, grounded by initialized pointer/size/capacity and actual assignment call.
// 0x00000001403397B0
Record* sub_00000001403397B0(const Record* first,const Record* last,Record* out){for(;first!=last;++first,++out)new(out) Record(*first);return out;}
