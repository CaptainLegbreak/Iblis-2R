#include <intrin.h>
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B4BD10(void* pOut, void* pCapacity, void* pSource, int nSize);   // 0x0000000140B4BD10
// iblis: differs the second argument is the text buffer's size here
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

struct Key_140AD3BF0
{
    unsigned long long aWords[2];
};
inline Key_140AD3BF0 CopyOf(const Key_140AD3BF0& t) { return t; }
struct Store_140AD3BF0;
unsigned int sub_0000000140AE4380(Store_140AD3BF0* pStore, const Key_140AD3BF0& tKey, unsigned int nSize);   // 0x0000000140AE4380
unsigned int sub_0000000140AE5920(Store_140AD3BF0* pStore, const Key_140AD3BF0& tKey);   // 0x0000000140AE5920
struct Callback_B2CA70;
struct F { float v; };
void sub_0000000140AB29D0(Callback_B2CA70* pCounter, const char* szName, void* pUnused, F fRatio);   // 0x0000000140AB29D0

struct Container_140AD3BF0
{
    void* p0000;
    Callback_B2CA70* pCounter;          // 0x08
    char pad_0010[0xC0];
    Store_140AD3BF0* pStore;                    // 0xD0
};

// Makes room for a file in the dynamic container; one that is there already is removed first.
// 0x0000000140AD3BF0
unsigned char sub_0000000140AD3BF0(Container_140AD3BF0* pThis, const Key_140AD3BF0* pKey, unsigned int nSize)
{
    unsigned int nError = sub_0000000140AE4380(pThis->pStore, CopyOf(*pKey), nSize);
    if (nError == 12)
    {
        char szFile[0x21];
        sub_0000000140B4BD10(szFile, reinterpret_cast<void*>(sizeof(szFile)), const_cast<Key_140AD3BF0*>(pKey), 16);
        sub_0000000140AB29D0(pThis->pCounter, "dynamic_container.reserve.file_already_exists", nullptr, F{ 1.0f }); 
        nError = sub_0000000140AE5920(pThis->pStore, CopyOf(*pKey));
        if (nError != 0)
        {
            char szKey[0x21];
            sub_0000000140B4BD10(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140AD3BF0*>(pKey), 16);
            sub_0000000140B57020("tact", 4, "<>", 0, "Failed to remove file from dynamic container (for realloc) using key %s. Error (%u): %s", szKey, nError, g_0000000141C2D560[nError]);
            nError = 12;
        }
        else
            nError = sub_0000000140AE4380(pThis->pStore, CopyOf(*pKey), nSize);
    }
    if (nError != 0)
    {
        char szKey[0x21];
        sub_0000000140B4BD10(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140AD3BF0*>(pKey), 16);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to reserve space in dynamic container using key %s. Error (%u): %s", szKey, nError, g_0000000141C2D560[nError]);
    }
    return sub_0000000140AB7BF0(nError);
}
