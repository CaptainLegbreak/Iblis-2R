// Destructor body of a file holder: resets the vtable to 0x141EA49F0 and closes the file at +0x08. Written from the
// disassembly as a plain function.

struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);

struct sub_0000000141257970_Object
{
    const void* pVtable;                             // +0x00
    _iobuf* pFile;                                   // +0x08
};

extern const void* const g_0000000141EA49F0;   // 0x0000000141EA49F0

// 0x0000000141257970
void sub_0000000141257970(sub_0000000141257970_Object* pObject)
{
    pObject->pVtable = &g_0000000141EA49F0;
    if (pObject->pFile)
    {
        fclose(pObject->pFile);
        pObject->pFile = nullptr;
    }
}
