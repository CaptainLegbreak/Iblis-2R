
## 2r-lanes0406-esk (esk), 2026-12-16 21:02:34

Original-image compatibility: guarded runner uses authenticated original88ea, recovered and absent ranges excluded. Fresh source reconstruction; reviewed full brief.

Seven probes. Five-argument observed source234 B vs240 B. A diagnostic sixth overwritten incoming formal puts message copy at observed sixth incoming home and reaches240 B/41 differing scheduling bytes, but two guarded covered callers only establish five inputs, with no sixth setup. This sixth formal is NOT an established original prototype; keep as labelled diagnostic only, not canonical source. Best.cpp may retain that diagnostic due numeric distance. Bool staging reserves extra local slot; duplicate dispatch arms316 B rejected. Honest five-input source below. Import identification GetMessageTime is supported by no-argument signed LONG use as message timestamp in Storm handler dispatch and Microsoft documentation: https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getmessagetime . It remains unregistered because no EQUAL submission.
```cpp
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(void*,int);
extern "C" __declspec(dllimport) long GetMessageTime();
struct Handler_140BB57A0 {virtual void Slot0();virtual void Dispatch(void*&,unsigned&,unsigned long long&,long long&,void*&,long long&);};
struct Holder_140BB57A0 {unsigned long long value;Handler_140BB57A0* Get(){if(*(const unsigned char*)this&1)return (Handler_140BB57A0*)(value&~1ull);return (Handler_140BB57A0*)this;}};

// Forwards a window message and message time to its registered Storm handler.
// 0x0000000140BB57A0
void sub_0000000140BB57A0(void* window,unsigned message,unsigned long long wparam,long long lparam,void* extra){
 if(((Holder_140BB57A0*)GetWindowLongPtrW(window,-21))->Get()){
 auto holder=(Holder_140BB57A0*)GetWindowLongPtrW(window,-21);long long time=GetMessageTime();void* arg=extra;long long lp=lparam;unsigned long long wp=wparam;unsigned msg=message;void* hwnd=window;holder->Get()->Dispatch(hwnd,msg,wp,lp,arg,time);
 }}

```
