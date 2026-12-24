// The dynamic initializer of a large global: constructs its array of 150 text records and its array of 65 entries,
// sets up an empty small vector with in-place room for two items, and registers its destructor with atexit.
#include <new>

extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

typedef unsigned long long size_t;

struct Text_140583190
{
	void* pFirst;                    // +0x00
	void* pSecond;                   // +0x08
	char* pString;                   // +0x10
	unsigned long long nLength;      // +0x18
	unsigned long long nCapacity;    // +0x20, top bit set while pString is the local buffer
	char szBuffer[0xA0];             // +0x28
	void* pThird;                    // +0xC8
	void* pFourth;                   // +0xD0

	Text_140583190();   // 0x0000000140583190
};

struct Entry_140583280
{
    char unk0x00[0x1E8];

    Entry_140583280();   // 0x0000000140583280
};

void sub_00000001415270B0();   // 0x00000001415270B0

struct Global_1400373E0
{
    char unk0x00[0x38];
    Text_140583190 aTexts[150];         // 0x38
    Entry_140583280 aEntries[65];       // 0x7EC8
    void* pData;                        // 0xFAB0
    unsigned long long nSize;           // 0xFAB8
    unsigned long long nCapacity;       // 0xFAC0, top bit set while pData is the local buffer
    char aBuffer[0x170];                // 0xFAC8
    unsigned long long nExtraA;         // 0xFC38
    void* pExtraB;                      // 0xFC40

    Global_1400373E0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x8000000000000002ULL;
        nExtraA = 0;
        pExtraB = nullptr;
    }
};

struct Global_140583CC0;
extern Global_140583CC0 g_0000000141D27930;   // 0x0000000141D27930

// 0x00000001400373E0
void sub_00000001400373E0()
{
    new ((char*)&g_0000000141D27930) Global_1400373E0;
    atexit(sub_00000001415270B0);
}
