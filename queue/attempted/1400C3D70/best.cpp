void sub_000000014006E5A0(unsigned long long*,const unsigned long long*); // 0x000000014006E5A0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Target{virtual void Destroy(int);};
struct Callable{unsigned long long words[5];Callable():words{1,0,0,0,0}{}Callable& operator=(const Callable& other){if(this!=&other)sub_000000014006E5A0(words,other.words);return *this;}~Callable(){Target* target;if(*reinterpret_cast<unsigned char*>(words)&1)target=reinterpret_cast<Target*>(words[0]&~1ull);else target=reinterpret_cast<Target*>(this);if(target){target->Destroy(0);sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));}}};
struct Owner{char prefix[0x18];unsigned long long count;};
void sub_00000001400C3EB0(Owner*,Callable*); // 0x00000001400C3EB0
// 0x00000001400C3D70
unsigned long long sub_00000001400C3D70(Owner* self,const Callable& source){Callable copy;copy=source;unsigned long long index=self->count;self->count=index+1;sub_00000001400C3EB0(self,&copy);return index;}
