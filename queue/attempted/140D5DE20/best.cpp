#include <intrin.h>
struct SoundCount_140D5DE20{void* unknown;int count;};
struct SoundData_140D5DE20{void* unknown;SoundCount_140D5DE20* refs;void* native;};
struct SoundHandle_140D5DE20{SoundData_140D5DE20* data;};
// non-original: compiler memory boundary preserves the observed materialized empty predicate.
inline bool IsEmpty_140D5DE20(SoundCount_140D5DE20* refs){bool empty=refs?refs->count==0:true;_ReadWriteBarrier();return empty;}
struct SoundOwner_140D5DE20{void** vtable;bool Invalid(SoundHandle_140D5DE20* handle){return ((bool(*)(SoundOwner_140D5DE20*,SoundHandle_140D5DE20*))vtable[54])(this,handle);}};
bool sub_0000000140D593E0(SoundOwner_140D5DE20*,SoundHandle_140D5DE20*,int); // 0x0000000140D593E0
// Inferred sound-channel pending parameter update, with handle-count validity check.
// 0x0000000140D5DE20
bool sub_0000000140D5DE20(SoundOwner_140D5DE20* self,SoundHandle_140D5DE20* handle,void* value){if(!handle->data)return false;if(IsEmpty_140D5DE20(handle->data->refs))return false;if(self->Invalid(handle))return false;auto native=(char*)handle->data->native;if(!native)return false;*(unsigned*)(native+0xA4)|=0x20000;*(unsigned*)(native+0xA8)|=0x20000;*(void**)(native+0xB0)=value;return sub_0000000140D593E0(self,handle,0);}
