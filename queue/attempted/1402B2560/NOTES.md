
## 2r-lanes0709-esk (esk), 2026-12-17 00:40:47

28B segment array object38/count40,width10,height14. Current width/height are next segmentposition minus input segmentposition, or total bounds for last. Heightadjust all followingy/totalheight, optionalwidthadjust allfollowingx/totalwidth. Natural source283B vs267: dataRDI/inputRSI vsnativeRSI/inputRDI; extra countR9copy after first dimension subtraction, firstloopstrideR8/countR9 vsnativeR9/R8; loopalignmentadds16B. Const input, countreference and initialdatalocal inert; explicit dimension accessor boundaries inert.3compiles, no flags modified.
