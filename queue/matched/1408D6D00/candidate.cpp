struct alignas(8) Object_1408D77E0{char unknown[0x68];};
void sub_00000001408D76D0(Object_1408D77E0*,Object_1408D77E0*); // 0x00000001408D76D0
void sub_00000001408D77E0(Object_1408D77E0*); // 0x00000001408D77E0
struct Array{Object_1408D77E0*data;unsigned long long count;Object_1408D77E0*End(){return data+count;}};
inline void DestroyRange(Object_1408D77E0*first,Object_1408D77E0*last){for(;first!=last;++first)sub_00000001408D77E0(first);}
inline Object_1408D77E0* MoveRange(Object_1408D77E0*first,Object_1408D77E0*last,Object_1408D77E0*out){for(;first!=last;++out,++first)sub_00000001408D76D0(out,first);return out;}
// Generic erase of one observed104B element; actual assignment and destruction entries retained.
// 0x00000001408D6D00
Object_1408D77E0* sub_00000001408D6D00(Array*self,Object_1408D77E0*position){auto result=position;position=MoveRange(position+1,self->End(),position);DestroyRange(position,self->End());--self->count;return result;}

