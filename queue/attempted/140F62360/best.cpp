#include <cstring>
struct Span{unsigned char*data;unsigned count,stride;Span():data(nullptr),count(0),stride(0){}Span(unsigned char*p,unsigned n,unsigned s):data(p),count(n),stride(s){}Span(const Span&other){memcpy(this,&other,16);}Span&operator=(const Span&other){memcpy(this,&other,16);return *this;}};
struct Record{unsigned char*data;unsigned count,stride;unsigned long long unknown;};struct Table{char unknown[0x28];Record*rows;};struct Owner{Table*table;unsigned offset,count;};
extern unsigned g_0000000141D38140; // 0x0000000141D38140
inline Span Lookup(Table*table,unsigned id){auto row=table->rows+id;Span result(row->data,row->count,row->stride);if(result.data && result.count)return static_cast<const Span&>(result);return Span();}
inline Span Slice(const Span&base,unsigned offset,unsigned count){Span result(base.data+(unsigned)(base.stride*offset),count,base.stride);return static_cast<const Span&>(result);}
// Non-original typed16B span snapshots retain complete observed object representation.
// 0x0000000140F62360
Span* sub_0000000140F62360(Owner*self,Span*out,unsigned id){*out=Span();if(self->table && id!=g_0000000141D38140 && self->count){*out=Lookup(self->table,id);if(out->data && out->count){Span result(out->data+(unsigned)(out->stride*self->offset),self->count,out->stride);memcpy(out,&result,16);};}return out;}


