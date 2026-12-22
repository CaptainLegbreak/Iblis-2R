// iblis: std:c++17
void sub_0000000140F62900(char *);   // 0x0000000140F62900
extern const char g_00000001417B0E30[];   // 0x00000001417B0E30

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140F62C30
long long * sub_0000000140F62C30(long long *pObject)
{
    if (pObject != nullptr)
    {
        sub_0000000140F62900((char *)pObject);
        *(volatile int *)(pObject + 1) = 0;
        *(volatile int *)((long long)pObject + 0xc) = 0;
        *(volatile int *)(pObject + 3) = 0;
        pObject[7] = 0;
        pObject[8] = 0;
        pObject[9] = 0;
        *(volatile int *)(pObject + 2) = 0;
        *(short *)((long long)pObject + 0x14) = 0;
        *pObject = (long long)g_00000001417B0E30;
        return pObject;
    }
    return nullptr;
}
