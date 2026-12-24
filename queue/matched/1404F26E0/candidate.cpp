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
struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// Inferred aggregate fields and explicit optional view preserve observed copy/construct/reset cases.
struct Object_1404F26E0 { char first[0x58],second[0x58]; unsigned char kind; OptionalByte value; };
// 0x00000001404F26E0
Object_1404F26E0* sub_00000001404F26E0(Object_1404F26E0* self,Object_1404F26E0* other) {
 ((String_14007A040*)self->first)->MoveFrom(*(String_14007A040*)((String_14007A040*)other->first));
 ((String_14007A040*)self->second)->MoveFrom(*(String_14007A040*)((String_14007A040*)other->second));
 self->kind=other->kind; self->value=other->value; return self;
}


