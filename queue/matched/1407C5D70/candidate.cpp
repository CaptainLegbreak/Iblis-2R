struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char buffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct SaveMount_1407C9F30{char unknown[0x38];const char* text;unsigned long long length;};
bool sub_00000001407C9F30(SaveMount_1407C9F30*); // 0x00000001407C9F30
struct Status_1407C5D70{int code,detail;};
void sub_00000001407CA5E0(SaveMount_1407C9F30*,Status_1407C5D70*,const char*); // 0x00000001407CA5E0
extern void* g_0000000141E29F38; // 0x0000000141E29F38
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*,long,long*);
struct Operation_1407C5D70{SaveMount_1407C9F30* mount;Status_1407C5D70* status;bool active;};
// Inferred completion cleanup: preserve mount path, signal semaphore and report failure.
// 0x00000001407C5D70
void sub_00000001407C5D70(Operation_1407C5D70* self){if(self->active){String_140035890 path;sub_000000014005CDA0(&path,self->mount->text,self->mount->length);sub_00000001407C9F30(self->mount);ReleaseSemaphore(g_0000000141E29F38,1,nullptr);if(self->status->detail)sub_00000001407CA5E0(self->mount,self->status,"OnUnmountFailed");if((path.nCapacity&0x8000000000000000ull)==0){auto data=path.pData;sub_0000000140BB4BD0()->Free(data);}}}
