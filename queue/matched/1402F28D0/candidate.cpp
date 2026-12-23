// Full primary Maze.cpp1006 PickDrlgMapFile; exact parent2F2B10 passes actual(Level*,Map*,picked).
extern "C" void* memset(void*,int,unsigned long long);using U64=unsigned long long;
struct Seed{unsigned low,high;};struct Build{int id,divisor,random;Build*next;};struct Record{int id;char gap4[0x38];int files;};struct Map{int id,picked;Record*record;};struct Level{char gap[0x1E0];int type;Seed seed;Build*build;};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct Allocator{virtual void Slot0();virtual void*Allocate(U64,U64);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
inline Build*AllocateBuild(){sub_00000001407D0100();return static_cast<Build*>(reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(sizeof(Build),16));}
inline unsigned Random(Seed*s){U64 value=static_cast<U64>(s->high)+static_cast<U64>(s->low)*0x6AC690C5;s->high=static_cast<unsigned>(value>>32);s->low=static_cast<unsigned>(value);return static_cast<unsigned>(value);}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
// 0x00000001402F28D0
void sub_00000001402F28D0(Level* pLevel, Map* pDrlgMap, int picked)
{
    if (picked != -1)
    {
        pDrlgMap->picked = picked;
        return;
    }

    const int nLevelDef = pDrlgMap->record->id;
    const int nFiles = pDrlgMap->record->files;
    int nLvlPrestId = 0;
    switch (pLevel->type)
    {
    case 3:
        nLvlPrestId = 52;
        break;

    case 4:
        nLvlPrestId = 108;
        break;

    case 7:
        nLvlPrestId = 167;
        break;

    case 8:
        nLvlPrestId = 205;
        break;

    case 10:
        nLvlPrestId = 257;
        break;

    case 13:
        nLvlPrestId = 301;
        break;

    case 17:
        nLvlPrestId = 413;
        break;

    case 18:
        nLvlPrestId = 481;
        break;

    case 22:
        nLvlPrestId = 753;
        break;

    case 24:
        nLvlPrestId = 664;
        break;

    case 25:
        nLvlPrestId = 704;
        break;

    case 28:
        nLvlPrestId = 836;
        break;

    case 33:
        nLvlPrestId = 1002;
        break;

    case 34:
        nLvlPrestId = 1058;
        break;

    case 35:
        nLvlPrestId = 1052;
        break;

    default:
        nLvlPrestId = nLevelDef;
        break;
    }

    if (nLevelDef > nLvlPrestId && nLevelDef < nLvlPrestId + 16)
    {
        Build* pDrlgBuild = pLevel->build;
        while (pDrlgBuild)
        {
            if (pDrlgBuild->id == nLevelDef)
            {
                break;
            }
            pDrlgBuild = pDrlgBuild->next;
        }

        if (!pDrlgBuild)
        {
            pDrlgBuild = (Build*)AllocateBuild();
            memset(pDrlgBuild, 0, sizeof(Build));
            pDrlgBuild->id = nLevelDef;
            pDrlgBuild->divisor = nFiles;
            pDrlgBuild->random = Limited(&pLevel->seed, nFiles);
            pDrlgBuild->next = pLevel->build;
            pLevel->build = pDrlgBuild;
        }

        pDrlgBuild->random = (pDrlgBuild->random + 1) % pDrlgBuild->divisor;
        pDrlgMap->picked = pDrlgBuild->random;
    }
}
