struct sub_00000001400AB570_State;
sub_00000001400AB570_State* sub_00000001400D4F90(void*); // 0x00000001400D4F90
struct Record_1400D81C0{int first;int index;char rest[0x70];};struct Owner_1400D81C0;
Record_1400D81C0* sub_00000001400D81C0(Owner_1400D81C0*,int); // 0x00000001400D81C0
void* sub_00000001400EACE0(void*,int); // 0x00000001400EACE0
struct Slot{unsigned flags;unsigned short first,second;char rest[12];};
// non-original: reference-result helper expresses the same flag update boundary.
inline void Apply(Slot* p,bool& result){bool enabled=false;if((p->first&0x800)||(p->second&0x800))enabled=result;if(p->flags&~8u)result=enabled;}
// 0x00000001400EB3A0
int sub_00000001400EB3A0(void* self,int index){bool result=true;auto record=sub_00000001400D81C0(reinterpret_cast<Owner_1400D81C0*>(sub_00000001400D4F90(self)),index);if(!sub_00000001400EACE0(self,index)&&record->index>=0){auto slot=reinterpret_cast<Slot*>(reinterpret_cast<char*>(self)+0xB78)+record->index;Apply(slot,result);}return result;}


