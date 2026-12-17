struct Resource{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void* Open(void*,void*,void*,unsigned);virtual void Slot7();virtual unsigned GetFlags();virtual void Slot9();virtual void Slot10();virtual bool Ready();};
struct Router:Resource{char prefix8[0x18];Resource* primary;Resource* secondary;};
struct Args{void* a;void* b;void* c;};
inline void* Open(Resource* resource,const Args& args,unsigned flags){return resource->Open(args.a,args.b,args.c,flags);}
// 0x0000000140F49940
void* sub_0000000140F49940(Router* self,void* a,void* b,void* c,unsigned mask){Args args{a,b,c};unsigned flags=self->GetFlags()&mask;auto selected=self->primary;if(!selected)selected=self->secondary;if((flags&2)&&self->secondary&&self->secondary->Ready()){auto secondary=self->secondary;if(secondary){auto result=Open(secondary,args,flags);if(result)return result;}}return Open(selected,args,flags);}

