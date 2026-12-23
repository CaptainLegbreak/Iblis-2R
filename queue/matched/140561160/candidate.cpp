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
struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
// Inferred aggregate fields and explicit optional view preserve observed copy/construct/reset cases.
struct Object_140561160 { char first[0x58],second[0x58]; unsigned char kind; OptionalByte value; };
// 0x0000000140561160
Object_140561160* sub_0000000140561160(Object_140561160* self,Object_140561160* other) {
 ((String_140088E90*)self->first)->MoveFrom(*(String_140088E90*)((String_140088E90*)other->first));
 ((String_140088E90*)self->second)->MoveFrom(*(String_140088E90*)((String_140088E90*)other->second));
 self->kind=other->kind; self->value=other->value; return self;
}


