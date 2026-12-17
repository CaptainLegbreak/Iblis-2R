struct Binding_140172A40 {unsigned short key,result,unknown;};
extern Binding_140172A40 g_00000001419EAF82[2]; // 0x00000001419EAF82
struct Node_140172A40 {unsigned short key;unsigned short pad;int type;Node_140172A40* next;};
struct Owner_140172A40 {void* unknown;Node_140172A40* first;};
extern Owner_140172A40* g_0000000141ED9E28; // 0x0000000141ED9E28
extern unsigned short g_0000000141EDB004; // 0x0000000141EDB004
extern unsigned short g_0000000141EDAFF0[]; // 0x0000000141EDAFF0
inline unsigned short Nth_140172A40(int wanted){auto o=g_0000000141ED9E28;if(o){int index=0;for(auto p=o->first;p;p=p->next)if(p->type==0){if(index==wanted)return p->key;++index;}}return 0xffff;}
// 0x0000000140172A40
unsigned short sub_0000000140172A40(unsigned short key){
 for(int i=0;i<2;++i)if(g_00000001419EAF82[i].key==key)return g_00000001419EAF82[i].result;
 int index=0;auto current=Nth_140172A40(index);
 while(current!=0xffff){
 if(current!=key){long long i=0;for(;i<g_0000000141EDB004;++i)if(g_0000000141EDAFF0[i]==current)break;if(i==g_0000000141EDB004)return current;}
 current=Nth_140172A40(++index);
 }
 return 0xffff;
}
