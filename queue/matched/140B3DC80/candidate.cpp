#include "D2R/Allocator.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern void* g_0000000141777478[];   // 0x0000000141777478

struct Allocator_140B3DC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Array_140B1B2C0;
void sub_0000000140B1B2C0(Array_140B1B2C0* pArray) noexcept;   // 0x0000000140B1B2C0

struct File_140B3DC00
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
// 0x0000000140B3DC80
File_140B3DC00* sub_0000000140B3DC80(File_140B3DC00* self,unsigned flags){
 sub_0000000140B1B2C0((Array_140B1B2C0*)self->aMember);
 if(self->hFile!=(void*)-1){CloseHandle(self->hFile);self->hFile=(void*)-1;}
 if(!(*(const unsigned char*)&self->nTaggedAllocator&1))((Allocator_140B3DC00*)(self->nTaggedAllocator&~1ull))->Free(self->pBuffer);
 self->pVtbl=(const char*)g_0000000141777478;
 if(flags&1)GetAllocator()->Free(self);
 return self;
}
