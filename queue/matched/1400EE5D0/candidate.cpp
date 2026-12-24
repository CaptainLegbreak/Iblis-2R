#pragma pack(push,1)
struct Record {char unknown[0xBB];int alternate;char gap[8];int alias;char tail[0x138-0xCB];};
struct Entry_1405A1630 {int unknown;int id;int gap;void* value;};
#pragma pack(pop)
struct DataTables_14009AA00 {char unknown[0x4E0];Record* records;int count;};
extern DataTables_14009AA00* g_0000000141D259F0; // 0x0000000141D259F0
extern int g_0000000141DEAC94; // 0x0000000141DEAC94
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern Entry_1405A1630** g_0000000141D23060; // 0x0000000141D23060
extern unsigned long long g_0000000141D23068; // 0x0000000141D23068
// Inferred record alias lookup. Packed fields and record stride follow observed offsets.
// 0x00000001400EE5D0
void* sub_00000001400EE5D0()
{
 bool alias=false;auto data=g_0000000141D259F0;int index=g_0000000141DEAC94;Record* record;
 if(data->count && index>=0 && index<data->count){record=data->records+index;if((*(char*)&g_0000000141C79046)){int other=record->alternate;if(other>0 && other<data->count){record=data->records+other;alias=true;}}}else record=nullptr;
 auto first=g_0000000141D23060;auto last=first+g_0000000141D23068;
 for(;first!=last;++first){auto entry=*first;if(entry->id==index || (alias && entry->id==record->alias))return entry->value;}
 return nullptr;
}
