extern "C" int __GSHandlerCheck(void*, void*, void*, void*); // 0x1414E05D4
extern "C" unsigned __int64 __security_cookie; // 0x14189C178
extern "C" void __security_check_cookie(unsigned __int64); // 0x1414DF870
void FormatPath(char*, const char*, ...); // 0x1400B2540
bool PALETTE_LoadPaletteFiles(const char*); // 0x140660330
struct Palette;
extern Palette currentPalette; // 0x141CB18F0
void RefreshPalette(Palette*); // 0x1404B6750

// 0x140660A20
int PALETTE_LoadActPalette(unsigned char act)
{
    char filename[272];
    unsigned int number = static_cast<unsigned int>(act) + 1u;
    FormatPath(filename, "%s\\palette\\act%d\\%s", "data\\global", number >= 1u ? number : 1u, "pal.pl2");
    bool loaded = PALETTE_LoadPaletteFiles(filename);
    RefreshPalette(&currentPalette);
    return loaded;
}
