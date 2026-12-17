void sub_00000001400781C0(unsigned long long*,const unsigned long long*); // 0x00000001400781C0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Target{virtual void Destroy(int);};
struct Callable{unsigned long long words[5];Callable():words{1,0,0,0,0}{}Callable& operator=(const Callable& other){if(this!=&other)sub_00000001400781C0(words,other.words);return *this;}~Callable(){Target* target;if(*reinterpret_cast<unsigned char*>(words)&1)target=reinterpret_cast<Target*>(words[0]&~1ull);else target=reinterpret_cast<Target*>(this);if(target){target->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}};
struct Owner{char prefix[0x18];unsigned long long count;};
void sub_00000001400DB690(Owner*,Callable*); // 0x00000001400DB690
// 0x00000001400DB550
unsigned long long sub_00000001400DB550(Owner* self,const Callable& source){Callable copy;copy=source;unsigned long long index=self->count;self->count=index+1;sub_00000001400DB690(self,&copy);return index;}
