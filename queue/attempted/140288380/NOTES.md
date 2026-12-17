
## 2r-lanes0709-esk (esk), 2026-12-17 08:29:16

Four scratch probes268/288/284/284 native284. Normal flag checks collapse to BT8/14 andone flagload. Labelled DWORDmemcmp mask equality forces observedMOV/AND fullDWORD results; compilerbarrier between them forces native seconddata-pointerload. Independent inventory revalidation compilerbarrier after failed firstEligible retains native duplicatedheader check; withoutit compilerdedup returns0 immediately forbadheader, pushingfirstJNE fromshorttonear(+4B). Now entirebody length284,21different bytes are outputRDI/itemRBX vsnativeoutputRBX/itemRDI pluscorresponding prologuehomes +8/+10 vsnative+10/+18. Inventory member boundary inert. Current source faithfullylabels nonoriginal boundaries, no exact claim.
