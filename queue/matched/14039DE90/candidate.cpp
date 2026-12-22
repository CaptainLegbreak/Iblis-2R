#include <intrin.h>
#include <algorithm>
// Non-original explicit closure/row/list prefixes; captured argument references and order are observed, actual per-row callback remains a real external call.
struct Row{char data[0xa0];};struct Array{Row* data;unsigned long long count;};struct List{char pad[0x118];Array rows;};struct Unit{char pad[0x88];List* stats;};
struct Callback{void*& target;Unit*& unit;bool& enabled;void operator()(Row&); // 0x000000014039DF40
};
inline Array* Rows(Unit* unit){if(!unit)return nullptr;if(!unit->stats)return nullptr;return &unit->stats->rows;}
// 0x000000014039DE90
// non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
void sub_000000014039DE90(Unit* unit,void* target,bool enabled){auto rows=Rows(unit);Callback callback{target,unit,enabled};/* non-original compiler boundary retains observed named-capture copy before by-value algorithm invocation. */for (int nOnce = 1; nOnce; --nOnce) {}std::for_each(rows->data,rows->data+rows->count,callback);}
