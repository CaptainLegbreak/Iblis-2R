#include <new>
#include <cstring>
#include <utility>
struct Value { unsigned long long word; char block[32]; unsigned long long owned[8]; Value(Value&& other){word=other.word;std::memcpy(block,other.block,32);owned[0]=other.owned[0];other.owned[0]=0;owned[1]=other.owned[1];other.owned[1]=0;owned[2]=other.owned[2];other.owned[2]=0;owned[3]=other.owned[3];other.owned[3]=0;owned[4]=other.owned[4];other.owned[4]=0;owned[5]=other.owned[5];other.owned[5]=0;owned[6]=other.owned[6];other.owned[6]=0;owned[7]=other.owned[7];other.owned[7]=0;} };
// Inferred104B value move construction range; field extents grounded by all observed writes.
// 0x00000001408D7550
Value* sub_00000001408D7550(Value* first,Value* last,Value* out){while(first!=last){new(out) Value(std::move(*first));++out;++first;}return out;}



