#include <intrin.h>
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BC60B0(void* pOut, void* pCapacity, void* pSource, int nSize);   // 0x0000000140BC60B0
// iblis: differs the second argument is the text buffer's size here
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

struct Key_140B4DB50
{
    unsigned long long aWords[2];
};
inline Key_140B4DB50 CopyOf(const Key_140B4DB50& t) { return t; }
struct Store_140B4DB50;
unsigned int sub_0000000140B5E2E0(Store_140B4DB50* pStore, const Key_140B4DB50& tKey, unsigned int nSize);   // 0x0000000140B5E2E0
unsigned int sub_0000000140B5F880(Store_140B4DB50* pStore, const Key_140B4DB50& tKey);   // 0x0000000140B5F880
struct Callback_B2CA70;
struct F { float v; };
void sub_0000000140B2CA70(Callback_B2CA70* pCounter, const char* szName, void* pUnused, F fRatio);   // 0x0000000140B2CA70

struct Container_140B4DB50
{
    void* p0000;
    Callback_B2CA70* pCounter;          // 0x08
    char pad_0010[0xC0];
    Store_140B4DB50* pStore;                    // 0xD0
};

// Makes room for a file in the dynamic container; one that is there already is removed first.
// 0x0000000140B4DB50
unsigned char sub_0000000140B4DB50(Container_140B4DB50* pThis, const Key_140B4DB50* pKey, unsigned int nSize)
{
    unsigned int nError = sub_0000000140B5E2E0(pThis->pStore, CopyOf(*pKey), nSize);
    if (nError == 12)
    {
        char szFile[0x21];
        sub_0000000140BC60B0(szFile, reinterpret_cast<void*>(sizeof(szFile)), const_cast<Key_140B4DB50*>(pKey), 16);
        sub_0000000140B2CA70(pThis->pCounter, "dynamic_container.reserve.file_already_exists", nullptr, F{ 1.0f }); 
        nError = sub_0000000140B5F880(pThis->pStore, CopyOf(*pKey));
        if (nError != 0)
        {
            char szKey[0x21];
            sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140B4DB50*>(pKey), 16);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to remove file from dynamic container (for realloc) using key %s. Error (%u): %s", szKey, nError, g_0000000141D1C710[nError]);
            nError = 12;
        }
        else
            nError = sub_0000000140B5E2E0(pThis->pStore, CopyOf(*pKey), nSize);
    }
    if (nError != 0)
    {
        char szKey[0x21];
        sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140B4DB50*>(pKey), 16);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to reserve space in dynamic container using key %s. Error (%u): %s", szKey, nError, g_0000000141D1C710[nError]);
    }
    return sub_0000000140B31BB0(nError);
}
