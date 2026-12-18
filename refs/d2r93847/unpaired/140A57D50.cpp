// D2R-only: looks the key up in the global registry and returns the result by value. Written from the disassembly.

struct Unk_140A57D50_Result
{
    void* pFirst;    // +0x00
    void* pSecond;   // +0x08

    // a non-trivial copy (likely a shared pointer): the result is built straight into the caller's return slot
    Unk_140A57D50_Result(const Unk_140A57D50_Result& tOther);
};

struct Unk_140A57D50_Registry
{
    Unk_140A57D50_Result sub_0000000140A57BA0(const unsigned long long& nKey);   // 0x0000000140A57BA0
};

extern Unk_140A57D50_Registry* g_00000001434CA9A8;   // 0x00000001434CA9A8

// 0x0000000140A57D50
Unk_140A57D50_Result sub_0000000140A57D50(unsigned long long nKey)
{
    return g_00000001434CA9A8->sub_0000000140A57BA0(nKey);
}
