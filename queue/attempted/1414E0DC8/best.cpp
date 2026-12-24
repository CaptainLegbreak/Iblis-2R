// 0x00000001414E0DC8  deletes an object's critical section and frees its buffer (runtime-style code)

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);

extern "C" void free(void* pMemory);

struct sub_00000001414E0DC8_Object
{
    char pad00[0x28];
    char aCriticalSection[0x28];    // 0x28
    void* pBuffer;                  // 0x50
    int nCount;                     // 0x58
    int nCapacity;                  // 0x5C
};

// 0x00000001414E0DC8
void sub_00000001414E0DC8(sub_00000001414E0DC8_Object* pObject)
{
    DeleteCriticalSection(pObject->aCriticalSection);
    if (pObject->pBuffer)
    {
        free(pObject->pBuffer);
        pObject->pBuffer = nullptr;
    }
    pObject->nCount = 0;
    pObject->nCapacity = 0;
}
