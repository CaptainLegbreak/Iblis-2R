#include "D2R/Allocator.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern void* g_000000014168A150[];   // 0x000000014168A150

struct Allocator_140AC3C40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Array_140AA13F0;
void sub_0000000140AA13F0(Array_140AA13F0* pArray) noexcept;   // 0x0000000140AA13F0

struct File_140AC3C40
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x48 - 0x08];
    unsigned long long nTaggedAllocator;    // 0x48
    void* pBuffer;                          // 0x50
    char unk0x58[0x98 - 0x58];
    void* hFile;                            // 0x98
    char aMember[8];                        // 0xA0
};

// non-original: inferred scalar deleting-destructor adapter; underlying file cleanup verified at B3DC00.
// 0x0000000140AC3CC0
File_140AC3C40* sub_0000000140AC3CC0(File_140AC3C40* self,unsigned flags){
 sub_0000000140AA13F0((Array_140AA13F0*)self->aMember);
 if(self->hFile!=(void*)-1){CloseHandle(self->hFile);self->hFile=(void*)-1;}
 if(!(*(const unsigned char*)&self->nTaggedAllocator&1))((Allocator_140AC3C40*)(self->nTaggedAllocator&~1ull))->Free(self->pBuffer);
 self->pVtbl=(const char*)g_000000014168A150;
 if(flags&1)GetAllocator()->Free(self);
 return self;
}
