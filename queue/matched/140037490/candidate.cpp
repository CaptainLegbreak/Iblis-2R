// The dynamic initializer of a large global: constructs its array of 150 text records and its array of 65 entries,
// sets up an empty small vector with in-place room for two items, and registers its destructor with atexit.
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Text_1405F1F90
{
	void* pFirst;                    // +0x00
	void* pSecond;                   // +0x08
	char* pString;                   // +0x10
	unsigned long long nLength;      // +0x18
	unsigned long long nCapacity;    // +0x20, top bit set while pString is the local buffer
	char szBuffer[0xA0];             // +0x28
	void* pThird;                    // +0xC8
	void* pFourth;                   // +0xD0

	Text_1405F1F90();   // 0x00000001405F1F90
};

struct Entry_1405F2080
{
    char unk0x00[0x1E8];

    Entry_1405F2080();   // 0x00000001405F2080
};

void sub_00000001415B5830();   // 0x00000001415B5830

struct Global_140037490
{
    char unk0x00[0x38];
    Text_1405F1F90 aTexts[150];         // 0x38
    Entry_1405F2080 aEntries[65];       // 0x7EC8
    void* pData;                        // 0xFAB0
    unsigned long long nSize;           // 0xFAB8
    unsigned long long nCapacity;       // 0xFAC0, top bit set while pData is the local buffer
    char aBuffer[0x170];                // 0xFAC8
    unsigned long long nExtraA;         // 0xFC38
    void* pExtraB;                      // 0xFC40

    Global_140037490()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x8000000000000002ULL;
        nExtraA = 0;
        pExtraB = nullptr;
    }
};

extern char g_0000000141E16BB0[];   // 0x0000000141E16BB0

// 0x0000000140037490
void sub_0000000140037490()
{
    new (g_0000000141E16BB0) Global_140037490;
    atexit(sub_00000001415B5830);
}
