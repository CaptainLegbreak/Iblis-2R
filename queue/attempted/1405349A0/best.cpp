struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890*,const View_140111C30*); // 0x0000000140111C30
struct String_1405349A0{char* data;unsigned __int64 size,capacity;char buffer[155];};
struct Array_1405349A0{String_1405349A0* data;unsigned __int64 count,capacity;String_1405349A0* Data()const{return data;}unsigned __int64 Size()const{return count;}unsigned __int64 Capacity()const{return capacity&0x7fffffffffffffffull;}String_1405349A0* End()const{return data+count;}unsigned __int64 IndexOf(const String_1405349A0* p)const{return p-data;}void sub_00000001405349A0(const String_1405349A0&);};
void sub_00000001405355E0(Array_1405349A0*,unsigned __int64); // 0x00000001405355E0
// non-original: inferred inline155 engine-string specialization, size184 agrees native stride and verified111C30 capacity154.
// 0x00000001405349A0
void Array_1405349A0::sub_00000001405349A0(const String_1405349A0& value){
 unsigned __int64 index=IndexOf(&value);
 auto oldCapacity=Capacity();if(Size()==oldCapacity)sub_00000001405355E0(this,oldCapacity+1);
 auto destination=End();auto source=&value;if(index<Size())source=Data()+index;
 sub_0000000140111C30((String_140035890*)destination,(const View_140111C30*)source);++count;
}

