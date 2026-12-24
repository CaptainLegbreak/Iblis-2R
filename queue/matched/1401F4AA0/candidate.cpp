// Non-original minimal relative intrusive-link and owner prefixes; signed32 backlink delta follows verified23A2A0.
struct Link{Link* next;unsigned long long previous;};struct ListNode{void* value;Link link;};struct Owner{unsigned count,padding;ListNode* nodes;};
void sub_00000001401F5700(ListNode*); // 0x00000001401F5700
void sub_00000001401F55F0(Owner*); // 0x00000001401F55F0
extern void* g_0000000141637160[]; // 0x0000000141637160
inline void Unlink(Link* link){if(auto next=link->next){auto prev=link->previous;Link** where;if(!(prev&1)&&prev){int delta=(int)(unsigned long long)link-(int)next->previous;where=(Link**)((char*)prev+delta);}else where=(Link**)(prev&~1ULL);*where=next;link->next->previous=link->previous;link->next=nullptr;link->previous=0;}}
struct Object239750{void** vtable;ListNode own;int flag,pad;Owner children;};
// 0x00000001401F4AA0
void sub_00000001401F4AA0(Object239750* self){self->vtable=g_0000000141637160;self->flag=0;sub_00000001401F5700(&self->own);for(unsigned i=0;i<self->children.count;++i)sub_00000001401F5700(&self->children.nodes[i]);sub_00000001401F55F0(&self->children);sub_00000001401F5700(&self->own);Unlink(&self->own.link);}
