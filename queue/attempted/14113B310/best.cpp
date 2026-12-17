struct Storage_1400781C0{unsigned __int64 aWords[5];};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0*,Storage_1400781C0*); // 0x00000001400781C0
struct Array_14113B310{Storage_1400781C0* data;unsigned __int64 count,capacity;};
void sub_0000000140C2D740(Array_14113B310*,unsigned __int64); // 0x0000000140C2D740
// non-original: generic alias-aware callable storage append, explicit empty tag initialization.
// 0x000000014113B310
void sub_000000014113B310(Array_14113B310* self,Storage_1400781C0* value){
 unsigned __int64 index=value-self->data;
 if(self->count==(self->capacity&0x7fffffffffffffffull))sub_0000000140C2D740(self,(self->capacity&0x7fffffffffffffffull)+1);
 auto dest=self->data+self->count;
 if(index<self->count)value=self->data+index;
 dest->aWords[0]=1;sub_00000001400781C0(dest,value);++self->count;
}

