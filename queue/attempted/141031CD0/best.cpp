
extern int g_0000000141D38140; // 0x0000000141D38140
struct sub_0000000141032140_Pair{void* pFirst;void* pSecond;};
sub_0000000141032140_Pair sub_0000000141032140(); // 0x0000000141032140
struct Entry_141031CD0{unsigned int n0,nPacked;};
struct Source_141031CD0{char unknown0[0x28];Entry_141031CD0** ppPages;};
struct Column_141031CD0{char* pData;unsigned int nCount,nStride;char unknown10[8];};
struct Table_141031CD0{char unknown0[0x28];Column_141031CD0* pColumns;};
struct Registry_141031CD0{char unknown0[0x38];Table_141031CD0** ppTables;};
// 0x0000000141031CD0
void sub_0000000141031CD0(unsigned int nAttribute,Source_141031CD0* source,unsigned int nId,Registry_141031CD0* registry,sub_0000000141032140_Pair* out){if(nId!=static_cast<unsigned int>(g_0000000141D38140)){nId=source->ppPages[static_cast<unsigned long long>(nId)>>7][nId&127].nPacked;unsigned int index=static_cast<unsigned short>(nId);nId>>=16;char* data;unsigned int stride;if(nAttribute!=static_cast<unsigned int>(g_0000000141D38140)){auto column=&registry->ppTables[nId]->pColumns[nAttribute];if(column->pData&&(column->nStride-1)>14&&column->nCount){data=column->pData;stride=column->nStride;}else{data=nullptr;stride=0;}}else{data=nullptr;stride=0;}unsigned int offset=stride*index;*out=*reinterpret_cast<sub_0000000141032140_Pair*>(data+offset);}else *out=sub_0000000141032140();}
