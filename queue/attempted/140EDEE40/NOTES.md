
## 2r-lanes0406-esk (esk), 2026-12-16 21:02:49

Original-image compatibility: guarded runner uses authenticated original88ea, recovered and absent ranges excluded. Fresh source reconstruction; reviewed full brief.

Seven source probes: plain aggregate185 B, explicit observed16-byte copy203 B, float SSE copy201 B, captured-id predicate208 B, real std::find_if with forward iterator201 B. Original uses three preserved registers (indexRBX/layoutRDI/descriptorRSI), captured predicate reaches three but index/layout swapped and initial load order differs. Explicit aggregate copy is non-original and requires label if retained. Private diagnostic variants preserved; full current source below. No proof of original complete type or third-party class identity.
```cpp
#include <algorithm>
#include <iterator>
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 {float a[4];} __m128;
extern "C" __m128 _mm_loadu_ps(const float*);
extern "C" void _mm_storeu_ps(float*,__m128);
extern int g_0000000141D38140; // 0x0000000141D38140
struct Field_140EDEE40 {unsigned kind,type,other;};
struct Row_140EDEE40 {long long* offsets;unsigned long long unused;unsigned id;unsigned padding;};
struct Layout_140EDEE40 {char pad0[0x28];Field_140EDEE40* fields;char gap30[8];unsigned rowCount;unsigned gap3c;Row_140EDEE40* rows;void* gap48;char* dense;};
struct Rows_140EDEE40 {using iterator_category=std::forward_iterator_tag;using value_type=Row_140EDEE40;using difference_type=long long;using pointer=Row_140EDEE40*;using reference=Row_140EDEE40&;Row_140EDEE40* p;reference operator*()const{return *p;}Rows_140EDEE40& operator++(){++p;return *this;}bool operator==(Rows_140EDEE40 o)const{return p==o.p;}bool operator!=(Rows_140EDEE40 o)const{return p!=o.p;}};
inline long long* FindOffsets_140EDEE40(Layout_140EDEE40* l,unsigned id){Rows_140EDEE40 begin{l->rows},end{l->rows+l->rowCount};auto it=std::find_if(begin,end,[id](const Row_140EDEE40& r){return r.id==id;});return it==end?nullptr:(*it).offsets;}
struct Storage_140EDEE40 {char pad0[0x10];char* bytes;};
struct Value_140EDEE40 {void* data;union {struct {unsigned count,kind;};unsigned long long metadata;};Value_140EDEE40():data(nullptr),metadata(0){} Value_140EDEE40(void* p,unsigned c,unsigned k):data(p),count(c),kind(k){} Value_140EDEE40& operator=(const Value_140EDEE40& v){_mm_storeu_ps((float*)this,_mm_loadu_ps((const float*)&v));return *this;}};
struct View_140EDEE40 {Storage_140EDEE40* storage;unsigned gap08,count,gap10,id;Layout_140EDEE40* layout;Value_140EDEE40 sub_0000000140EDEE40(unsigned);};
// Resolves a typed field view from row-specific offsets or compact external storage.
// 0x0000000140EDEE40
Value_140EDEE40 View_140EDEE40::sub_0000000140EDEE40(unsigned index){Value_140EDEE40 result={};if(index==(unsigned)g_0000000141D38140)return result;auto offsetAt=[index](long long* offsets){return offsets[index];};auto l=layout;auto f=l->fields+index;if(f->type==1){long long* offsets=FindOffsets_140EDEE40(l,id);long long offset=offsetAt(offsets);void* data;if(offset>=0)data=storage->bytes+offset;else data=l->dense+((unsigned)~offset)*64ull;result=Value_140EDEE40{data,count,f->kind};}return result;}

```
