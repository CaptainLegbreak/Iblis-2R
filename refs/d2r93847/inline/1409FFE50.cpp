// Forwards the archive file to 0x141150F50 (tail call).

struct D2ArchiveFileStrc;

void sub_0000000141150F50(D2ArchiveFileStrc* pFile);   // 0x0000000141150F50

// 0x00000001409FFE50
void sub_00000001409FFE50(D2ArchiveFileStrc* pFile)
{
    sub_0000000141150F50(pFile);
}
