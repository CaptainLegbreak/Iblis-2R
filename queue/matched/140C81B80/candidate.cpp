#include <mutex>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Cache_140C81B80{char unknown[0x508198];int state;char gap[0xD4];void* lock;char gap278[8];unsigned long long capacity;void* unknown288;unsigned char* data;};
struct Manager{char unknown[0x508590];Cache_140C81B80* cache;};
Manager* sub_0000000140C062C0(); // 0x0000000140C062C0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Mutex_140C81B80{void* value;void lock(){AcquireSRWLockExclusive(this);}void unlock(){ReleaseSRWLockExclusive(this);}};
// non-original: qualified state read retains the observed discrete state load before comparison.
// Inferred locked byte mutation of an active cache, indexed only inside its capacity.
// 0x0000000140C81B80
bool sub_0000000140C81B80(unsigned long long index,unsigned char value){
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [=]() mutable -> bool
    {auto cache=sub_0000000140C062C0()->cache;if(cache){bool changed=false;{std::unique_lock<Mutex_140C81B80> guard(*(Mutex_140C81B80*)&cache->lock);if(*(const volatile int*)&cache->state==4&&index<cache->capacity){cache->data[index]=value;changed=true;}}return changed;}return false;    }();
}
