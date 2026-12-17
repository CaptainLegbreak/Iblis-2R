
## 2r-lanes0709-esk (esk), 2026-12-17 08:35:23

Four probes290/290/293/293 native295. Bounded Copy with manual Length compiles correct frame270/cookie260, allfields/buffers532 and3-char formatting. Separate inlineLength inert. Genuine strlen intrinsic restores native second-loop LEA RAX,buffer thenCMP[RAX+RBX], where manual loop foldedRSP addressing. Remaining firststrlen keeps sourceRDX and indexRAX; native keeps stringRAX and indexRCX, with corresponding memcpy setup and firstloopalignment differences. C++17 inert. No arbitraryalignment/padding inserted. Frame, GS and outerconditional structureexact; firstloopregister choice is remaining mechanism. Source current genuine strlen+actualformatter and boundedmemcpycounts, no fabricatedprimitive. Length293vs295 notactual2diffbytecount.
