#include <intrin.h>
struct SoundCount_140D5DE20{void* unknown;int count;};
struct SoundData_140D5DE20{void* unknown;SoundCount_140D5DE20* refs;void* native;};
struct SoundHandle_140D5DE20{SoundData_140D5DE20* data;};
// non-original: compiler memory boundary preserves the observed materialized empty predicate.
inline bool IsEmpty_140D5DE20(SoundCount_140D5DE20* refs){bool empty=refs?refs->count==0:true;_ReadWriteBarrier();return empty;}
struct SoundOwner_140D5DE20{void** vtable;bool Invalid(SoundHandle_140D5DE20* handle){return ((bool(*)(SoundOwner_140D5DE20*,SoundHandle_140D5DE20*))vtable[54])(this,handle);}};
bool sub_0000000140D593E0(SoundOwner_140D5DE20*,SoundHandle_140D5DE20*,int); // 0x0000000140D593E0
int sub_0000000140D59830(void*,int); // 0x0000000140D59830
// Inferred sound time range update; conversion helper's first formal is conservatively retained.
// 0x0000000140D5C360
bool sub_0000000140D5C360(SoundOwner_140D5DE20* self,SoundHandle_140D5DE20* handle,int first,int last,int firstUnit,int lastUnit){if(!handle->data)return false;if(IsEmpty_140D5DE20(handle->data->refs))return false;auto native=(char*)handle->data->native;if(!native)return false;*(int*)(native+0x30)=first;*(int*)(native+0x34)=last;*(int*)(native+0x38)=sub_0000000140D59830(self,firstUnit);*(int*)(native+0x3C)=sub_0000000140D59830(self,lastUnit);*(unsigned*)(native+0xA4)|=0x40;*(unsigned*)(native+0xA8)|=0x40;return sub_0000000140D593E0(self,handle,0);}
