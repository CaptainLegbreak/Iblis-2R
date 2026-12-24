struct Binding_140143C60 {unsigned short key,result,unknown;};
extern Binding_140143C60 g_00000001418FBF12[2]; // 0x00000001418FBF12
struct Node_140143C60 {unsigned short key;unsigned short pad;int type;Node_140143C60* next;};
struct Owner_140143C60 {void* unknown;Node_140143C60* first;};
extern Owner_140143C60* g_0000000141DEAB88; // 0x0000000141DEAB88
extern unsigned short g_0000000141DEBD94; // 0x0000000141DEBD94
extern unsigned short g_0000000141DEBD80[]; // 0x0000000141DEBD80
inline unsigned short Nth_140143C60(int wanted){auto o=g_0000000141DEAB88;if(o){int index=0;for(auto p=o->first;p;p=p->next)if(p->type==0){if(index==wanted)return p->key;++index;}}return 0xffff;}
// 0x0000000140143C60
unsigned short sub_0000000140143C60(unsigned short key){
 for(int i=0;i<2;++i)if(g_00000001418FBF12[i].key==key)return g_00000001418FBF12[i].result;
 int index=0;auto current=Nth_140143C60(index);
 while(current!=0xffff){
 if(current!=key){long long i=0;for(;i<g_0000000141DEBD94;++i)if(g_0000000141DEBD80[i]==current)break;if(i==g_0000000141DEBD94)return current;}
 current=Nth_140143C60(++index);
 }
 return 0xffff;
}
