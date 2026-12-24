#include "D2Assert.h"
using Size = unsigned long long;

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

struct Array_140275BC0;
void D2TxtRowVector_MoveFrom(Array_140275BC0* pThis, Array_140275BC0* pOther);   // 0x0000000140275BC0

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141640130

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

#pragma pack(push,1)
struct SeqRow{short sequence;unsigned char mode,frame,dir,event;};
#pragma pack(pop)
struct SeqInfo{SeqRow*first;int seqFrames,frames,rate,tail;};
struct D2DataTables{char prefix[0xB8];void*modeLink;char gap[0x1158-0xC0];D2TxtRowVector tTable;void*seqLink;SeqInfo*info;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

struct Table_0000000140761F90;
Table_0000000140761F90* sub_0000000140761F90();   // 0x0000000140761F90
struct Array
{
    void Resize(Size next);   // 0x0000000140274E30
};
// Actual ordinary sequence-info array resize, same source-established pointer/count physical view; all current inputs kept.
// 0x0000000140272AC0
void DATATBLS_LoadMonSeqTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[]={
 {"sequence",17,0,0,&pDataTables->seqLink},{"mode",13,0,2,&pDataTables->modeLink},
 {"frame",4,0,3,nullptr},{"dir",4,0,4,nullptr},{"event",4,0,5,nullptr},{"end",0,0,0,nullptr}};

    pDataTables->seqLink=((void*)sub_0000000140761F90());
    // Preserve the real publication pointer through the postprocess, as in the supported loader lifecycle.
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "monseq", "monseq", "monseq", pTbl, 6, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_140275BC0*)&tResult, (Array_140275BC0*)&tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom((Array_140275BC0*)pTarget, (Array_140275BC0*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
 if(pDataTables->tTable.nSize) {
 auto* p=(SeqRow*)pTarget->pData;
 ((Array*)(&pDataTables->info))->Resize((Size)(int)(p[pTarget->nSize-1].sequence+1));
 p=(SeqRow*)pTarget->pData;
 auto* end=p+pTarget->nSize;
 for(;p!=end;++p){
 auto n=p->sequence;
 if(!pDataTables->info[n].first)pDataTables->info[n].first=p;
 ++pDataTables->info[n].seqFrames;
 ++pDataTables->info[n].frames;
 pDataTables->info[n].rate=256;
 }
 }
}
