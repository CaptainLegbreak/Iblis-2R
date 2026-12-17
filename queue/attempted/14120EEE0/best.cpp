struct Unknown{char prefix[8];unsigned long long count;};
unsigned sub_0000000140A6CFB0(Unknown**);
unsigned sub_0000000141177120(void*); // 0x0000000141177120
struct Message{void* vptr;Unknown* unknown;unsigned flags,cached;void* child;};
extern Message* g_0000000141E0FE60; // 0x0000000141E0FE60
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
// 0x000000014120EEE0
unsigned sub_000000014120EEE0(Message* self){unsigned total=0;unsigned flags=self->flags;if(static_cast<unsigned char>(flags)){if(flags&1){auto child=self->child;if(!child)child=g_0000000141E0FE60->child;unsigned n=sub_0000000141177120(child);total=1+Varint(n)+n;flags=self->flags;}if(static_cast<unsigned char>(flags>>1)&1)total+=2;}if(self->unknown&&self->unknown->count)total+=sub_0000000140A6CFB0(&self->unknown);self->cached=total;return total;}

