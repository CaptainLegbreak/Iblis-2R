struct View_140F6C710{unsigned char* pData;unsigned int nCount,nStride;};
struct Worker_140F6C710{virtual void Slot0();virtual void Process(View_140F6C710*,View_140F6C710*,View_140F6C710*,void*);};
// 0x0000000140F6C710
void sub_0000000140F6C710(View_140F6C710* pFirst,View_140F6C710* pSecond,View_140F6C710* pThird,void* pContext,unsigned int nStart,unsigned int nEnd,Worker_140F6C710* pWorker)
{
 View_140F6C710 tSecond={pSecond->pData+(unsigned int)(pSecond->nStride*nStart),nEnd-nStart,pSecond->nStride};
 View_140F6C710 tThird={pThird->pData+(unsigned int)(pThird->nStride*nStart),nEnd-nStart,pThird->nStride};
 View_140F6C710 tFirst={pFirst->pData+(unsigned int)(pFirst->nStride*nStart),nEnd-nStart,pFirst->nStride};
 pWorker->Process(&tSecond,&tThird,&tFirst,pContext);
}
