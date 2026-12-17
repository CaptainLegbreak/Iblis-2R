struct Renderer{void**table;};struct Resource_140A2F2A0{void*prefix;void*value;};
struct Owner{char gap0[0x10];Renderer*renderer;char gap18[8];void*state;char gap28[0x10];void*notifier;};
struct Description{unsigned prefix;bool doubled;int count;void*data;};
struct Context{void*prefix;void*value;char gap10[0x50];Resource_140A2F2A0*link;};
void sub_0000000140A37810(char*); // 0x0000000140A37810
void sub_0000000140A1EA30(void*,Resource_140A2F2A0*); // 0x0000000140A1EA30
// non-original: explicit physical renderer vtable entry represents observed7argument dispatch without guessing unrelated interface members.
// 0x0000000140A30F40
void sub_0000000140A30F40(Owner*self,Description*desc,int width,int height,Context*context,unsigned flags){if(self->state)sub_0000000140A37810(reinterpret_cast<char*>(self)-0x20);int h=desc->doubled?height*2:height;int w=desc->doubled?width*2:width;auto renderer=self->renderer;using Fn=void(*)(Renderer*,void*,int,int,int,void*,unsigned long long);auto entry=reinterpret_cast<Fn>(renderer->table[0x36]);entry(renderer,desc->data,desc->count,w,h,context->value,flags);auto link=context->link;if(link&&link->value)sub_0000000140A1EA30(self->notifier,link);}

