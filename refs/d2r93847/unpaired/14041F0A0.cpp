// PLRSAVE_EnableSaveFileWriting. Body from Iblis-Codex (Source/D2Game/PLAYER/PlrSave.cpp, 1.14d 0x00530F30).
extern int gbWriteSaveFile;   // 0x000000014238D628

// 0x000000014041F0A0
void PLRSAVE_EnableSaveFileWriting(int nValue)
{
    gbWriteSaveFile = nValue;
}
