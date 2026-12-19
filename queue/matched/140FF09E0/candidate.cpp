struct View_140FF09E0{unsigned char* pData;unsigned int nCount,nStride;};
struct Worker_140FF09E0{virtual void Slot0();virtual void Process(View_140FF09E0*,View_140FF09E0*,View_140FF09E0*,void*);};
// 0x0000000140FF09E0
void sub_0000000140FF09E0(View_140FF09E0* pFirst,View_140FF09E0* pSecond,View_140FF09E0* pThird,void* pContext,unsigned int nStart,unsigned int nEnd,Worker_140FF09E0* pWorker)
{
 View_140FF09E0 tSecond={pSecond->pData+(unsigned int)(pSecond->nStride*nStart),nEnd-nStart,pSecond->nStride};
 View_140FF09E0 tThird={pThird->pData+(unsigned int)(pThird->nStride*nStart),nEnd-nStart,pThird->nStride};
 View_140FF09E0 tFirst={pFirst->pData+(unsigned int)(pFirst->nStride*nStart),nEnd-nStart,pFirst->nStride};
 pWorker->Process(&tSecond,&tThird,&tFirst,pContext);
}
