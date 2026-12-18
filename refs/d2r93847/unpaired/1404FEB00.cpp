// 0x00000001404FEB00  D2Game\src\Player\PlayerPets.cpp
// D2R-only (pets). The short form of 0x140501550: passes everything through, with an empty result record for the
// out parameter that the caller does not want.

struct PlayerPetResult
{
    void* pPet;                                        // +0x00
    int nCount;                                        // +0x08
};

void sub_0000000140501550_Spawn(void* p1, void* p2, void* p3, void* p4, int n5, PlayerPetResult* pResult);   // 0x0000000140501550

// 0x00000001404FEB00
void sub_00000001404FEB00_Spawn(void* p1, void* p2, void* p3, void* p4, int n5)
{
    PlayerPetResult tResult;
    tResult.pPet = nullptr;
    tResult.nCount = 0;
    sub_0000000140501550_Spawn(p1, p2, p3, p4, n5, &tResult);
}
