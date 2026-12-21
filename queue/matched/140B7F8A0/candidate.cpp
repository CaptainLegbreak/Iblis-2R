// 0x0000000140B7F8A0  curl_mime_data: sets a MIME part's content to a copy of the given data (zero-terminated when
// the size is CURL_ZERO_TERMINATED) and makes it read from memory.

#include <cstring>

typedef void* (*AllocFunc_140B7F8A0)(unsigned long long nSize);
extern AllocFunc_140B7F8A0 gpfn_0000000141998558;   // 0x0000000141998558

struct Object_140B7F4D0
{
	char unk0x00[0x18];
	int n18;                               // 0x18
	unsigned int nFlags;                   // 0x1C
	void* p20;                             // 0x20
	void* p28;                             // 0x28
	void* p30;                             // 0x30
	void (*pfnRelease)(void* pContext);    // 0x38
	void* pContext;                        // 0x40
	void* p48;                             // 0x48
	char unk0x50[0x78 - 0x50];
	void* p78;                             // 0x78
};

void sub_0000000140B7F4D0(Object_140B7F4D0* pThis);   // 0x0000000140B7F4D0

struct sub_0000000140B7EA00_Stream;
struct Stream_0000000140B7EA50;
unsigned long long sub_0000000140B7EA00(void* pBuffer, void* pUnused, unsigned long long nSize, sub_0000000140B7EA00_Stream* pStream);   // 0x0000000140B7EA00
int sub_0000000140B7EA50(Stream_0000000140B7EA50* pStream, long long nOffset, int nOrigin);   // 0x0000000140B7EA50
void sub_0000000140B7EA90(char* pThis);   // 0x0000000140B7EA90

extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

// 0x0000000140B7F8A0
int sub_0000000140B7F8A0(Object_140B7F4D0* part, const char* ptr, unsigned long long datasize)
{
    if (!part)
        return 43;
    sub_0000000140B7F4D0(part);
    if (ptr)
    {
        if (datasize == (unsigned long long)-1)
            datasize = strlen(ptr);
        part->p20 = gpfn_0000000141998558(datasize + 1);
        if (!part->p20)
            return 27;
        part->p78 = (void*)datasize;
        if (datasize)
            memcpy(part->p20, ptr, datasize);
        ((char*)part->p20)[datasize] = '\0';
        part->p28 = (void*)sub_0000000140B7EA00;
        part->p30 = (void*)sub_0000000140B7EA50;
        part->pfnRelease = (void (*)(void*))sub_0000000140B7EA90;
        part->nFlags |= 4;
        part->n18 = 1;
    }
    return 0;
}
