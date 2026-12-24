
## 2r-lanes0709-esk (esk), 2026-12-16 18:40:41

Item/property wrapper fully reconstructed:9 input args, calls2CD180(item,property+8 min,property+C max) to rollvalue, then2CDC90(version,operation,owner,item,rolledValue,stat,flag,0,arg8,arg9). Read both coveredcallee bodies independently through unchanged guard; secondreturnsint1/0. All machine operations match shape except unit frame0x50 vsoriginal0x60, shifting stackhomes and making last RSI restore4 bytes vsoriginal7. Original may retain outgoing unused/LTCG argument slots; no evidence to invent extraformal args. Baseline154 vs157. No paddinglocals introduced.
