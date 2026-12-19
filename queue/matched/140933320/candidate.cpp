extern int g_0000000141D38140; // 0x0000000141D38140
// Non-original observed token and embedded bitfield prefix views.
struct Flags_933320{unsigned char a;unsigned char flags:2;unsigned char reserved:6;unsigned char b;};
inline void ResetFlags_933320(Flags_933320* p){if(p){p->flags=0;p->a=0;}}
struct Owner_933320{void* first;void* second;int n10,n14,n18;char pad1C[12];unsigned int n28,pad2C,n30;Flags_933320 flags;char pad37;void* p38;void* p40;void* p48;int n50,n54,n58,n5C,n60;unsigned int n64;int n68,n6C,n70,n74,n78,n7C;};
// Resets owner tokens, pointers and the demonstrated low flag bits.
// 0x0000000140933320
void sub_0000000140933320(Owner_933320* p){if(p->second){p->second=0;p->first=0;}p->n10=g_0000000141D38140;p->n14=g_0000000141D38140;p->n18=g_0000000141D38140;p->n28=0;p->n30=0;p->p38=0;p->flags.b=0;p->p40=0;p->p48=0;ResetFlags_933320(&p->flags);p->n64=0;p->n50=g_0000000141D38140;p->n54=g_0000000141D38140;p->n58=g_0000000141D38140;p->n5C=g_0000000141D38140;p->n60=g_0000000141D38140;p->n68=g_0000000141D38140;p->n6C=g_0000000141D38140;p->n70=g_0000000141D38140;p->n74=g_0000000141D38140;p->n78=g_0000000141D38140;p->n7C=g_0000000141D38140;}
