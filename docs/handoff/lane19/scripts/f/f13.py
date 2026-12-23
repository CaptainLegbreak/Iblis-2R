import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('1404B3650','A pet that attacks in combat and otherwise walks to its target, each at a set chance, or stalls.',['TCA','CTA','CAT','ACT'],'''
    if (@CB@)
    {
        if (AI_RollPercentage(pUnit) < 80)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(10);
        return;
    }
    if (AI_RollPercentage(pUnit) < 50)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(10);
''',axes={'CB':['bCombat']})
