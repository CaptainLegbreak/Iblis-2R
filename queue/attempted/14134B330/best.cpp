extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Worker_14134B330;
void sub_0000000141345930(Worker_14134B330*,int,void*); // 0x141345930
bool sub_0000000141346940(void*,void**); // 0x141346940
struct Worker_14134B330{char prefix[0x30];char queue[0x280];unsigned char allow,stopped;char pad[6];void*lock;};struct Shared_14134B330{void*pad;int count;};
struct State_14134B330{void*pad;Worker_14134B330*worker;void*context;void*gap;Shared_14134B330*shared;bool Empty()const{if(!shared)return true;return shared->count==0;}};
struct Lock_14134B330{void*lock;Lock_14134B330(void*p):lock(p){AcquireSRWLockExclusive(lock);}~Lock_14134B330(){ReleaseSRWLockExclusive(lock);}};
// non-original: inferred task/worker views and genuine scoped exclusive-lock boundary.
// 0x14134B330
void sub_000000014134B330(State_14134B330*p){if(!p->Empty()){auto w=p->worker;unsigned char stopped;{Lock_14134B330 lock(&w->lock);stopped=w->stopped;}if(!stopped||p->worker->allow){sub_0000000141345930(w,0,p->context);void*item;while(sub_0000000141346940(w->queue,&item)){}}}}



