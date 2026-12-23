exec(open('/tmp/ho/g6.py').read())
X[:]=X[-1:]+X[8:9]+X[2:3]; AX['D']=AX['D'][:2]
import re
BODY=re.sub(r'    D2MonStatsTxt\* pMonStatsTxt = [^\n]*\n','@LM@\n',BODY)
BODY=re.sub(r'    const unsigned (?:char|long long) n(?:Tick)?Difficulty = [^\n]*\n(?:    const unsigned char& nDifficulty = nTickDifficulty;\n)?','@LN@\n',BODY)
BODY=BODY.replace('pMonStatsTxt->wAiParam','@PM@->wAiParam').replace('[nDifficulty]','[@PN@]').replace('pMonStatsTxt->nSkill','@PM@->nSkill')
AX['LM']=['    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;','','    D2MonStatsTxt*& pMonStatsTxt = pAiTickParam->pMonstatsTxt;']
AX['LN']=['    const unsigned char nDifficulty = pAiTickParam->nDifficulty;','','    const unsigned char& nDifficulty = pAiTickParam->nDifficulty;']
AX['PM']=['pMonStatsTxt','pAiTickParam->pMonstatsTxt']; AX['PN']=['nDifficulty','pAiTickParam->nDifficulty']
AX['A1']=['']
def KEEP(c): return {0:0,1:1}[c['D']]==c['U'] and (c['LM']==1)==(c['PM']==1) and (c['LN']==1)==(c['PN']==1)
AX['U']=AX['U'][:2]
