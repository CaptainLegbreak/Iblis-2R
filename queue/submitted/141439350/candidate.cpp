// iblis: lang:c
/* ICU common/umapfile.cpp: uprv_mapFile, Win32 version. */
#include <string.h>

typedef signed char UBool;
typedef void* HANDLE;

typedef struct SECURITY_ATTRIBUTES
{
    unsigned long nLength;
    void* lpSecurityDescriptor;
    int bInheritHandle;
} SECURITY_ATTRIBUTES;

typedef struct SECURITY_DESCRIPTOR
{
    unsigned char Revision;
    unsigned char Sbz1;
    unsigned short Control;
    void* Owner;
    void* Group;
    void* Sacl;
    void* Dacl;
} SECURITY_DESCRIPTOR;

__declspec(dllimport) HANDLE __stdcall CreateFileA(const char*, unsigned long, unsigned long, SECURITY_ATTRIBUTES*, unsigned long, unsigned long, HANDLE);
__declspec(dllimport) int __stdcall InitializeSecurityDescriptor(void*, unsigned long);
__declspec(dllimport) int __stdcall SetSecurityDescriptorDacl(void*, int, void*, int);
__declspec(dllimport) HANDLE __stdcall CreateFileMappingA(HANDLE, SECURITY_ATTRIBUTES*, unsigned long, unsigned long, unsigned long, const char*);
__declspec(dllimport) void* __stdcall MapViewOfFile(HANDLE, unsigned long, unsigned long, unsigned long, unsigned long long);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE);

typedef struct UDataMemory
{
    const void* vFuncs;                 /* 0x00 */
    const void* pHeader;                /* 0x08 */
    const void* toc;                    /* 0x10 */
    UBool heapAllocated;                /* 0x18 */
    void* mapAddr;                      /* 0x20 */
    void* map;                          /* 0x28 */
    int length;                         /* 0x30 */
} UDataMemory;

__forceinline void UDataMemory_init(UDataMemory* This)
{
    memset(This, 0, sizeof(UDataMemory));
    This->length = -1;
}

// 0x0000000141439350
UBool uprv_mapFile(UDataMemory* pData, const char* path)
{
    HANDLE map;
    HANDLE file;
    SECURITY_ATTRIBUTES mappingAttributes;
    SECURITY_ATTRIBUTES* mappingAttributesPtr = 0;
    SECURITY_DESCRIPTOR securityDesc;

    UDataMemory_init(pData);

    file = CreateFileA(path, 0x80000000, 1, 0, 3, 0x80 | 0x10000000, 0);
    if (file == (HANDLE)(long long)-1)
        return 0;

    if (InitializeSecurityDescriptor(&securityDesc, 1))
    {
        if (SetSecurityDescriptorDacl(&securityDesc, 1, 0, 0))
        {
            memset(&mappingAttributes, 0, sizeof(mappingAttributes));
            mappingAttributes.nLength = sizeof(mappingAttributes);
            mappingAttributes.lpSecurityDescriptor = &securityDesc;
            mappingAttributes.bInheritHandle = 0;
            mappingAttributesPtr = &mappingAttributes;
        }
    }

    map = CreateFileMappingA(file, mappingAttributesPtr, 2, 0, 0, 0);
    CloseHandle(file);
    if (map == 0)
        return 0;

    pData->pHeader = MapViewOfFile(map, 4, 0, 0, 0);
    if (pData->pHeader == 0)
    {
        CloseHandle(map);
        return 0;
    }
    pData->map = map;
    return 1;
}
