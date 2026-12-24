extern "C" __declspec(dllimport) long long GetWindowLongPtrW(void*,int);
extern "C" __declspec(dllimport) long GetMessageTime();
struct Handler_140B3B830 {virtual void Slot0();virtual void Dispatch(void*&,unsigned&,unsigned long long&,long long&,void*&,long long&);};
struct Holder_140B3B830 {unsigned long long value;Handler_140B3B830* Get(){if(*(const unsigned char*)this&1)return (Handler_140B3B830*)(value&~1ull);return (Handler_140B3B830*)this;}};
// Forwards a window message and message time to its registered Storm handler.
// 0x0000000140B3B830
void sub_0000000140B3B830(void* window,unsigned message,unsigned long long wparam,long long lparam,void* extra,unsigned msg){
 if(((Holder_140B3B830*)GetWindowLongPtrW(window,-21))->Get()){
 auto holder=(Holder_140B3B830*)GetWindowLongPtrW(window,-21);long long time=GetMessageTime();msg=message;void* arg=extra;long long lp=lparam;unsigned long long wp=wparam;{ void* hwnd=window;
 holder->Get()->Dispatch(hwnd,msg,wp,lp,arg,time); }
 }}
