#pragma pack(push,1)
struct Binding{unsigned action;unsigned short key;char unobserved[4];void SetKey(unsigned short value){key=value;}};
#pragma pack(pop)
extern Binding g_00000001418FA580[138]; // 0x1418FA580
inline bool Reserved(const Binding&entry){unsigned short key=entry.key;unsigned action=entry.action;if((unsigned short)(key-259)>1)return false;switch(action){case 34:case 36:case 37:case 57:return true;default:return false;}}
// non-original ordinary reserved-combination predicate over the observed key/action fields.
// 0x14012E0B0
void sub_000000014012E0B0(){for(int i=0;i<138;++i){auto&entry=g_00000001418FA580[i];if(entry.key>223&&entry.action<69){switch(entry.key){case 256:case 257:case 258:case 259:if(Reserved(entry))entry.SetKey(0xffff);break;case 260:if(Reserved(entry))entry.SetKey(0xffff);break;}}}}
