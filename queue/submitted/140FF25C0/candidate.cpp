
// non-original: selected readonly x snapshot preserves the observed separate scalar dimension load.
struct Dimensions{unsigned x,y,z,w;};struct Matrix{char bytes[64];};struct Resource{char prefix[0x10];void*context;};
using Callback=bool(*)(void*,void*,void*,const Matrix*,const Matrix*,const Dimensions*,const unsigned*,unsigned);
struct Owner{char gap0[0x18];Dimensions dimensions;unsigned region[3];unsigned flags;char gap38[0x20];Resource*resource;char gap60[0x4C];Matrix first,second;unsigned gap12C;Callback callback;};
// Inferred callback interface from actual dimension/region/matrix addresses and eight physical arguments.
// 0x0000000140FF25C0
bool sub_0000000140FF25C0(Owner*self,void*arg,void*unused,void*extra){auto resource=self->resource;if(!resource)return false;auto dims=&self->dimensions;struct A{unsigned v;A(unsigned n):v(n){}}a(dims->w*dims->z*dims->y);unsigned x=*reinterpret_cast<volatile const unsigned*>(&dims->x);unsigned bytes=x*a.v;if(!bytes)return false;auto callback=self->callback;if(!callback)return false;return callback(resource->context,arg,extra,&self->first,&self->second,dims,self->region,(~self->flags)&15);}





