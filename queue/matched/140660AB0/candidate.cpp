extern "C" int __GSHandlerCheck(void*, void*, void*, void*); // 0x1414E05D4
extern "C" unsigned __int64 __security_cookie; // 0x14189C178
extern "C" void __security_check_cookie(unsigned __int64); // 0x1414DF870
void FormatPath(char*, const char*, ...); // 0x1400B2540
bool PALETTE_LoadPaletteFiles(const char*); // 0x140660330

// 0x140660AB0
int PALETTE_LoadPalettes(void* context, const char* path)
{
    char filename[272];
    if (!context) {
        FormatPath(filename, "%s\\%s", "data\\global", "palette\\act1\\pal.pl2");
        PALETTE_LoadPaletteFiles(filename);
        return 1;
    }
    PALETTE_LoadPaletteFiles(path);
    return 1;
}
