
## 2r-lanes0709-esk (esk), 2026-12-17 09:42:08

Four scratch compiles. Helper Dead switch244/native243; boolreturn usesSHR/AND, intreturn usesMOV/AND, native TESTmemory (1Bshorter); forceinline inert. Actual directswitch inprimary265 because it duplicates cold returnpaths. Source284120 setup startsMOV EDX1/MOVR8D EDX/MOVR9B1 versusnative sharedMOVR9B1 andtwoMOVZX, same total setupsize butdifferentbytes; boolenabledlocal inert. Townlevelswitch1/40/75/103/109 exactsubtractchain. Primary graph/ABI correctlymodelled, no dummybranches orpadding.
