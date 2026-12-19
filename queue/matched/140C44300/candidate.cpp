extern "C" __declspec(dllimport) unsigned long WaitForSingleObject(void*,unsigned long);
extern "C" __declspec(dllimport) int ReleaseSemaphore(void*,long,long*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Lock_140C44300 {void* srw;unsigned long long readers;void* semaphore;
 void LockReader(){AcquireSRWLockExclusive(this);if(++readers==1)WaitForSingleObject(semaphore,~0ul);ReleaseSRWLockExclusive(this);}
 void UnlockReader(){AcquireSRWLockExclusive(this);if(--readers==0)ReleaseSemaphore(semaphore,1,nullptr);ReleaseSRWLockExclusive(this);}
};
struct Guard_140C44300 {Lock_140C44300* reader;bool ownsReader;char gap09[7];Lock_140C44300* writer;bool ownsWriter;char gap19[7];unsigned kind,mode;bool dirty;};
// Activates a pending reader or writer guard on a replacement lock.
// 0x0000000140C44300
bool sub_0000000140C44300(Guard_140C44300* p,Lock_140C44300* q){if(p->mode==2){if(p->kind==1){WaitForSingleObject(q->semaphore,~0ul);if(p->ownsWriter)ReleaseSemaphore(p->writer->semaphore,1,nullptr);p->writer=q;p->ownsWriter=true;p->mode=1;p->dirty=true;return true;}q->LockReader();if(p->ownsReader)p->reader->UnlockReader();p->reader=q;p->ownsReader=true;p->mode=0;p->dirty=true;return true;}return false;}
