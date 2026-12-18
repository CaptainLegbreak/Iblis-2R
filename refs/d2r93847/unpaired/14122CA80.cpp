// Closes the find handle at +0x250 (FindClose) when it is valid and marks it invalid. Written from the disassembly.

extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFindFile);

struct sub_000000014122CA80_Self
{
    char _unk0x000[0x250];
    void* hFind;                                     // +0x250
};

// 0x000000014122CA80
void sub_000000014122CA80(sub_000000014122CA80_Self* pSelf)
{
    if (pSelf->hFind != reinterpret_cast<void*>(-1))
    {
        FindClose(pSelf->hFind);
        pSelf->hFind = reinterpret_cast<void*>(-1);
    }
}
