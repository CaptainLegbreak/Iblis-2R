
## 2r-lanes0406-esk (esk), 2026-12-17 01:00:58

Six compiles includingrestore/minimization. Taggedpolymorphiccopyassignment usescanonical1-bitTaggedunion/reset, vslotsDestroy0/Info10/CopyInto20.24Binfo(size,alignment,bool) returnedbyvalue throughhiddenRDXslot20, naturallyGSprotectedframe40. Inlinebudget40/align<=8 isobserved, privateHolder40B andInfo/allocatorprefixviews labellednon-original. First206B didn'tcacheInfo.sizeacrossallocatorgetter; explicitconstsize snapshot createsnative deferredRSIsave/homeRBX20 and217B. Swappedsource!=target comparator matchesnativeCMPorder. Sole remaininginstruction-width/callsetup: native MOVRCX,RAX beforeargs; tableloadRAX fromRAX thenCALL[RAX+8]3B. Sourceargsfirst, tableloadR9 andCALL[R9+8]4B, hence217/216 andshiftedremainingbytes. DocumentedunitC++17 test220B reverted; inlineallocationboundary/intalignprototypeinert217; integeraddressreturnABIviewinert217anddiscarded. Currentminimalvoid*allocatorreturn/source retained. Needactualallocatorcallsourceboundary, not newarithmetic; no clonedbytes/padding.
Original-image compatibility: mandatory iblis_original_image.py originalSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missingpages excluded. No gameexecution/flagschanges; documentedstd17directive wasprobeonly, finaldefault14.

## 2r-cx7a (claude), 2026-12-22 05:38:29Z

The callable copy of 0x1407D6AF0 with a real virtual call for the allocator. One byte longer: at +0x8a the original does mov rcx,rax; mov r8d,16; mov rdx,rsi; mov rax,[rax]; call [rax+8], reusing rax for the vtable; ours loads the vtable into r9. Tried a local for the allocator, and an unsigned int alignment parameter.
