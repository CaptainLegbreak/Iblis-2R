// Non-original minimal relative intrusive-link and owner prefixes; signed32 backlink delta follows verified23A2A0.
struct Link{Link* next;unsigned long long previous;};struct ListNode{void* value;Link link;};struct Owner{unsigned count,padding;ListNode* nodes;};
void sub_000000014023A3B0(ListNode*); // 0x000000014023A3B0
void sub_000000014023A2A0(Owner*); // 0x000000014023A2A0
extern void* g_0000000141723398[]; // 0x0000000141723398
inline void Unlink(Link* link){if(auto next=link->next){auto prev=link->previous;Link** where;if(!(prev&1)&&prev){int delta=(int)(unsigned long long)link-(int)next->previous;where=(Link**)((char*)prev+delta);}else where=(Link**)(prev&~1ULL);*where=next;link->next->previous=link->previous;link->next=nullptr;link->previous=0;}}
struct Object239750{void** vtable;ListNode own;int flag,pad;Owner children;};
// 0x0000000140239750
void sub_0000000140239750(Object239750* self){self->vtable=g_0000000141723398;self->flag=0;sub_000000014023A3B0(&self->own);for(unsigned i=0;i<self->children.count;++i)sub_000000014023A3B0(&self->children.nodes[i]);sub_000000014023A2A0(&self->children);sub_000000014023A3B0(&self->own);Unlink(&self->own.link);}
