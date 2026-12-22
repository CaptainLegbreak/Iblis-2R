// iblis: std:c++17
// Calls the function pointer at +0x08 with the second argument.

struct sub_000000014006C8D0_Object
{
    char unk0x00[0x8];
    long long (*pfnCallback)(void* pValue);   // +0x08
};

// 0x000000014006C8D0
long long sub_000000014006C8D0(sub_000000014006C8D0_Object* pObject, void* pValue)
{
    return pObject->pfnCallback(pValue);
}
