// iblis: std:c++17
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
struct Entry_140329BB0{char data[0x78];};
struct Collection_140329BB0{Entry_140329BB0* data;unsigned __int64 count;template<class Fn>void ForEach(Fn fn)const{auto current=data;auto remaining=count;if(remaining)do{fn(*current);--remaining;++current;}while(remaining);}};
struct Owner_140329BB0{char unknown[0x3838];Collection_140329BB0 entries;};
struct Callback_140329BB0{unsigned __int64 tick;Owner_140329BB0** owner;unsigned char* flag;int* value;void operator()(Entry_140329BB0&); // 0x0000000140329FD0
};
// non-original: inferred captured-reference callback and ordinary by-value iteration copy, original lambda identity unknown.
// 0x0000000140329BB0
void sub_0000000140329BB0(Owner_140329BB0* self,void*,unsigned char flag,int value){
 Callback_140329BB0 callback{GetTickCount64(),&self,&flag,&value};self->entries.ForEach(callback);
}


