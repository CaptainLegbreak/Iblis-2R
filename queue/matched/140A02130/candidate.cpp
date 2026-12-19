// non-original: volatile reset views preserve the observed clear-before-allocator-snapshot order.
struct Allocator_140A02130{void*pad[2];void(*Free)(Allocator_140A02130*,void*);};struct Block_140A02130{unsigned long long a,b;};
void sub_0000000140A02540(Block_140A02130*,Allocator_140A02130*); // 0x0000000140A02540
struct State_140A02130{char pad[0x18];Allocator_140A02130*volatile allocator;int flag;char p24[12];unsigned long long n30;void*p38;Block_140A02130 b40,b50;unsigned long long n60;void*p68;Block_140A02130 b70,b80;char p90[0x18];void*volatile pa8;char pb0[0x30];void*volatile pe0;};
// 0x0000000140A02130
void sub_0000000140A02130(State_140A02130*s){s->pa8=nullptr;s->pe0=nullptr;auto a=s->allocator;sub_0000000140A02540(&s->b50,a);sub_0000000140A02540(&s->b40,a);if(s->p38)a->Free(a,s->p38);s->p38=nullptr;s->n30=0;sub_0000000140A02540(&s->b80,a);sub_0000000140A02540(&s->b70,a);if(s->p68)a->Free(a,s->p68);s->p68=nullptr;s->n60=0;s->flag=0;s->allocator=nullptr;}
