#include <cstdio>
// Non-original minimal tagged-list root and file path prefix; each raw next pointer uses the actual runtime link offset.
struct Node{char p[0x28];const char* value;};struct Root{char p[0x10];int offset1;char p14[0xc];unsigned long long head1;char p28[0x30];int offset2;char p5c[0xc];unsigned long long head2;char p70[0x78];char path[1];};
void* sub_0000000140B408A0(const char*,const char*); // 0x0000000140B408A0
int sub_00000001401F3360(void*,const char*,...); // 0x00000001401F3360
inline int End(unsigned long long value){return (value&1)||!value;}
inline Node* First(unsigned long long value){return End(value)?nullptr:(Node*)value;}
__forceinline void Save(void* file,unsigned long long head,const int& offset,const char* format){for(auto current=First(head);!End((unsigned long long)current);){auto raw=*(unsigned long long*)((char*)current+offset+8);auto next=First(raw);sub_00000001401F3360(file,format,current->value);current=next;}}
// 0x00000001401F47C0
int sub_00000001401F47C0(Root* self){auto file=sub_0000000140B408A0(self->path,"w");if(!file)return 0;Save(file,self->head1,self->offset1,"%s\n");Save(file,self->head2,self->offset2,"!%s\n");fclose((FILE*)file);return 1;}


