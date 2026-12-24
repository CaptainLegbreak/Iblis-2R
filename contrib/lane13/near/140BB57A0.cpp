extern "C" __declspec(dllimport) long long GetWindowLongPtrW(void*,int);
extern "C" __declspec(dllimport) long GetMessageTime();
struct Handler_140BB57A0 {virtual void Slot0();virtual void Dispatch(void*&,unsigned&,unsigned long long&,long long&,void*&,long long&);};
struct Holder_140BB57A0 {unsigned long long value;Handler_140BB57A0* Get(){if(*(const unsigned char*)this&1)return (Handler_140BB57A0*)(value&~1ull);return (Handler_140BB57A0*)this;}};
// Forwards a window message and message time to its registered Storm handler.
// 0x0000000140BB57A0
void sub_0000000140BB57A0(void* window,unsigned message,unsigned long long wparam,long long lparam,void* extra,unsigned msg){
 if(((Holder_140BB57A0*)GetWindowLongPtrW(window,-21))->Get()){
 auto holder=(Holder_140BB57A0*)GetWindowLongPtrW(window,-21);long long time=GetMessageTime();msg=message;void* arg=extra;long long lp=lparam;unsigned long long wp=wparam;{ void* hwnd=window;
 holder->Get()->Dispatch(hwnd,msg,wp,lp,arg,time); }
 }}
