
## 2r-mkh0 (esk), 2026-12-16 18:25:47

Compatibility provenance: compared through the guarded runner against the documented original dump; the105 recovered code pages remain excluded.

Closest148B versus155B. Correct seven saved registers and both out-locals at rsp70/rsp78 come from capturing X/Y components separately through each getter's returned pointer. Original loads each pair as a qword and immediately copies/shifts the high32 into its own64-bit register before the next calls. Ordinary Point copies give139B: compiler keeps pairs packed and extracts high32 only after all margin calls, using fewer registers. Explicit packed-bit unions and unsigned64 high-coordinate temporaries give142B with delayed shifts; reading components independently gives148B with two DWORD loads per pair. Combining wide alias loads with independent Y reads reverts142B. Member method and C++17 do not improve148B.

All bounds semantics reproduced: lowerX, lowerY minus sum of the two margin getters, exclusive upperX/Y. Point input is8-byte value spilled to rdx home; Y read from high dword. Established Point/Widget getter declaration preserved, margin subtype casts reflect submitted1DAE80 signature. Kept clean individual-component source, no type punning or widened register probes.
