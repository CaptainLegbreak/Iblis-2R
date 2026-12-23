#pragma pack(push,1)
struct Record {char unknown[0xBB];int alternate;char gap[8];int alias;char tail[0x138-0xCB];};
struct Entry_140610610 {int unknown;int id;int gap;void* value;};
#pragma pack(pop)
struct DataTables_1400AB780 {char unknown[0x518];Record* records;int count;};
extern DataTables_1400AB780* g_0000000141E14C70; // 0x0000000141E14C70
extern int g_0000000141ED9F34; // 0x0000000141ED9F34
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern Entry_140610610** g_0000000141E122A0; // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8; // 0x0000000141E122A8
// Inferred record alias lookup. Packed fields and record stride follow observed offsets.
// 0x000000014010D990
void* sub_000000014010D990()
{
 bool alias=false;auto data=g_0000000141E14C70;int index=g_0000000141ED9F34;Record* record;
 if(data->count && index>=0 && index<data->count){record=data->records+index;if((*(char*)&g_0000000141D6826A)){int other=record->alternate;if(other>0 && other<data->count){record=data->records+other;alias=true;}}}else record=nullptr;
 auto first=g_0000000141E122A0;auto last=first+g_0000000141E122A8;
 for(;first!=last;++first){auto entry=*first;if(entry->id==index || (alias && entry->id==record->alias))return entry->value;}
 return nullptr;
}


