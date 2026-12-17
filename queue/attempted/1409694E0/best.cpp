#include <string.h>
#pragma pack(push,4)
struct Record_9694E0{unsigned int kind;const char*name;char padC[8];bool value;char rest[0x17];};
struct Records_9694E0{Record_9694E0*data;};
struct Object_9694E0{void*pad0;Records_9694E0*records;char pad10[0x20];int mode;char pad34[8];void*properties;unsigned long long count;};
#pragma pack(pop)
struct Property_9694E0{void*unknown;const unsigned char*data;};
bool sub_0000000140E0FB10(void*,unsigned long long,const char*,Property_9694E0*); // 0x0000000140E0FB10
inline int CompareName_9694E0(const char*a,const char*b){unsigned int x=(unsigned char)*a++;unsigned int y=(unsigned char)*b++;while(x&&x==y){x=(unsigned char)*a++;y=(unsigned char)*b++;}return (int)x-(int)y;}
// Non-original inferred packed asset metadata and explicit/implicit single-joint skinning flags.
// 0x00000001409694E0
bool sub_00000001409694E0(Object_9694E0*p){bool value=false,found=false;Record_9694E0*record=p->records?p->records->data:nullptr;for(;record&&record->kind;++record){if(CompareName_9694E0("BoneWeights",record->name)==0){value=record->value;found=true;break;}}Property_9694E0 property;bool single;if(sub_0000000140E0FB10(p->properties,p->count,"needsSingleJointSkinning",&property))single=*reinterpret_cast<const bool*>(property.data);else single=false;if(!found&&p->mode==1){if(single)value=true;}return value;}





