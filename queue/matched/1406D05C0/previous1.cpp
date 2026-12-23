extern "C" int __GSHandlerCheck(void*, void*, void*, void*); // 0x14156EC14
extern "C" unsigned __int64 __security_cookie; // 0x14198B178
extern "C" void __security_check_cookie(unsigned __int64); // 0x14156DEB0
extern const char paletteRoot[]; // 0x14171ACD8
void FormatPath(char*, const char*, ...); // 0x1400C9B00
bool PALETTE_LoadPaletteFiles(const char*); // 0x1406CFED0
extern const char actPaletteFormat[]; // 0x141747340
extern const char paletteName[]; // 0x141747338
struct Palette;
extern Palette currentPalette; // 0x141DA0B00
void RefreshPalette(Palette*); // 0x140525020

// 0x1406D05C0
int PALETTE_LoadActPalette(unsigned char act)
{
    char filename[272];
    unsigned int number = static_cast<unsigned int>(act) + 1u;
    FormatPath(filename, actPaletteFormat, paletteRoot, number >= 1u ? number : 1u, paletteName);
    bool loaded = PALETTE_LoadPaletteFiles(filename);
    RefreshPalette(&currentPalette);
    return loaded;
}
