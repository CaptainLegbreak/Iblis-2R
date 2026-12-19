// iblis: std:c++17
// non-original: explicit optional assignment model; inactive storage is never read by source.
struct OptionalByte {
 unsigned char value; bool engaged;
 OptionalByte& operator=(const OptionalByte& other) {
  bool present=other.engaged; unsigned char temp;
  if(present)temp=other.value;
  if(present && engaged){value=temp;return *this;}
  if(present){value=temp;engaged=true;}
  else if(engaged) engaged=false;
  return *this;
 }
};
struct Inner_1405A26B0;
void sub_0000000140088E90(Inner_1405A26B0*,Inner_1405A26B0*); // 0x0000000140088E90
// Inferred aggregate fields and explicit optional view preserve observed copy/construct/reset cases.
struct Object_140561160 { char first[0x58],second[0x58]; unsigned char kind; OptionalByte value; };
// 0x0000000140561160
Object_140561160* sub_0000000140561160(Object_140561160* self,Object_140561160* other) {
 sub_0000000140088E90((Inner_1405A26B0*)self->first,(Inner_1405A26B0*)other->first);
 sub_0000000140088E90((Inner_1405A26B0*)self->second,(Inner_1405A26B0*)other->second);
 self->kind=other->kind; self->value=other->value; return self;
}


