
## 2r-whbo (claude), 2026-12-12 07:15:05

Parked: the original keeps pSrc in r11 across the call to 0x1409ABD40 (a leaf that never writes r11), so it saves only rbx.
That is LTCG's interprocedural register knowledge; a plain compile must treat r11 as clobbered and adds a second saved
register (46 bytes against 38). Candidate body is right: call 0x1409ABD40(&pSrc->aKey at +0x10, pOut), then
pOut->+0xA = pSrc->+0x1C. Same class as 0x140ECBF80.
