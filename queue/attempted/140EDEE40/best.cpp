typedef union __declspec(intrin_type) __declspec(align(16)) __m128 {float a[4];} __m128;
extern "C" __m128 _mm_loadu_ps(const float*);
extern "C" void _mm_storeu_ps(float*,__m128);
extern int g_0000000141D38140; // 0x0000000141D38140
struct Field_140EDEE40 {unsigned kind,type,other;};
struct Row_140EDEE40 {long long* offsets;unsigned long long unused;unsigned id;unsigned padding;};
struct Layout_140EDEE40 {char pad0[0x28];Field_140EDEE40* fields;char gap30[8];unsigned rowCount;unsigned gap3c;Row_140EDEE40* rows;void* gap48;char* dense;};
inline long long* FindOffsets_140EDEE40(Layout_140EDEE40* l,unsigned id){auto predicate=[id](const Row_140EDEE40& r){return r.id==id;};auto it=l->rows,end=it+l->rowCount;while(it!=end){if(predicate(*it))return it->offsets;++it;}return nullptr;}
struct Storage_140EDEE40 {char pad0[0x10];char* bytes;};
struct Value_140EDEE40 {void* data;union {struct {unsigned count,kind;};unsigned long long metadata;};Value_140EDEE40():data(nullptr),metadata(0){} Value_140EDEE40(void* p,unsigned c,unsigned k):data(p),count(c),kind(k){} Value_140EDEE40& operator=(const Value_140EDEE40& v){_mm_storeu_ps((float*)this,_mm_loadu_ps((const float*)&v));return *this;}};
struct View_140EDEE40 {Storage_140EDEE40* storage;unsigned gap08,count,gap10,id;Layout_140EDEE40* layout;Value_140EDEE40 sub_0000000140EDEE40(unsigned);};
// Resolves a typed field view from row-specific offsets or compact external storage.
// 0x0000000140EDEE40
Value_140EDEE40 View_140EDEE40::sub_0000000140EDEE40(unsigned index){Value_140EDEE40 result={};if(index==(unsigned)g_0000000141D38140)return result;auto offsetAt=[index](long long* offsets){return offsets[index];};auto l=layout;auto f=l->fields+index;if(f->type==1){long long* offsets=FindOffsets_140EDEE40(l,id);long long offset=offsetAt(offsets);void* data;if(offset>=0)data=storage->bytes+offset;else data=l->dense+((unsigned)~offset)*64ull;result=Value_140EDEE40{data,count,f->kind};}return result;}
