extern "C" int __GSHandlerCheck(void*, void*, void*, void*); // 0x14156EC14
extern "C" unsigned __int64 __security_cookie; // 0x14198B178
extern "C" void __security_check_cookie(unsigned __int64); // 0x14156DEB0
extern const char paletteRoot[]; // 0x14171ACD8
void FormatPath(char*, const char*, ...); // 0x1400C9B00
bool PALETTE_LoadPaletteFiles(const char*); // 0x1406CFED0
extern const char defaultPalette[]; // 0x141747320
extern const char paletteFormat[]; // 0x141729CBC

// 0x1406D0650
int PALETTE_LoadPalettes(void* context, const char* path)
{
    char filename[272];
    if (!context) {
        FormatPath(filename, paletteFormat, paletteRoot, defaultPalette);
        PALETTE_LoadPaletteFiles(filename);
        return 1;
    }
    PALETTE_LoadPaletteFiles(path);
    return 1;
}
