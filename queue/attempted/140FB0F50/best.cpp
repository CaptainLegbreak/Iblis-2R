#include <emmintrin.h>
// Non-original aligned slice copy class retains the observed full16-byte value-copy boundary.
struct __declspec(align(16)) Slice_1035220{const char* data;unsigned int count,padding;Slice_1035220():data(nullptr),count(0){}Slice_1035220(const char* p,unsigned int n):data(p),count(n){}Slice_1035220(const Slice_1035220& other){_mm_store_si128((__m128i*)this,_mm_castps_si128(_mm_load_ps((const float*)&other)));}};
struct Data_1035220{char pad[0x2b0];const char* data;unsigned int count;};
struct Context_1035220{void* unknown;Data_1035220* data;};
inline Slice_1035220 GetSlice_1035220(Context_1035220* context){if(context&&context->data){Slice_1035220 slice(context->data->data,context->data->count);return static_cast<const Slice_1035220&>(slice);}return Slice_1035220();}
struct Point3_1035220{float x,y,z;};
struct Output_1035220{Point3_1035220* data;unsigned int count;};
struct Index_1035220{const char* data;unsigned int unknown,stride;};
// Resolves indexed vector attributes or a default, then scales each output triple.
// 0x0000000140FB0F50
void sub_0000000140FB0F50(Output_1035220* output,Index_1035220* indices,Context_1035220* context,unsigned int offset,float multiplier,const float* fallback){Slice_1035220 slice=GetSlice_1035220(context);Point3_1035220* current=output->data;Point3_1035220* end=current+output->count;const char* index=indices->data;__m128 scale=_mm_set1_ps(multiplier);while(current<end){unsigned int n=*(const unsigned int*)index;const float* source=n<slice.count?(const float*)(slice.data+(unsigned long long)n*504+offset):fallback;__m128 value=_mm_mul_ps(scale,_mm_load_ps(source));_mm_storel_pi((__m64*)current,value);_mm_store_ss(&current->z,_mm_movehl_ps(value,value));++current;index+=indices->stride;}}
