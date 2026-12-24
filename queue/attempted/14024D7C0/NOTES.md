
## 2r-lanes0709-esk (esk), 2026-12-17 02:37:10

SOURCE FIDELITY REVIEW: one compile308vs292. The owned original body reads secondary-property ushort at local rsp+30 on cases3..7 without any preceding store; cases0..2 set secondary to primary+3. All eight switch destinations decoded through covered/authenticated owned jump table. Getter06CD90 takes only(version,id), no output-local pointer. Candidate explicitly labels this uninitialized-local model and is NOT a safe/original-source assertion. Do not silently initialize it or submit an exact under a false fidelity claim; owner review requested. No exact claim.
