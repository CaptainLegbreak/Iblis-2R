#include <algorithm>
struct Vector4{float x,y,z,w;};struct Object{char prefix[0x70];void*pointer;unsigned one,two;char gap80[0xC];Vector4 a,b,c;float value;};
// 0x0000000140F25DD0
void sub_0000000140F25DD0(Object*left,Object*right){std::swap(left->pointer,right->pointer);std::swap(left->one,right->one);std::swap(left->two,right->two);std::swap(left->a,right->a);std::swap(left->b,right->b);std::swap(left->c,right->c);std::swap(left->value,right->value);}
