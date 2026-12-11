.text
.align 4

#include <asm_setup.S>

# When a Koopaling jumps into a castle, the tower also has the jumping effect
.extern bossJump__12daWmToride_cFi
.extern PlayTorideJumpSndNoAnm
.global FixTowerJumpEffect
FixTowerJumpEffect:
    lwz r4, 0x35C(r30)
    cmpwi r4, 0
    bne _end

    # Only do the jump if the 'travel state' is 0
    b bossJump__12daWmToride_cFi
    blr
_end:
    # The above fix "dampens" the sound, since its designed to play twice
    b PlayTorideJumpSndNoAnm
    blr

.extern afterCheckFor423
.global ToadLevelCheckFor423
ToadLevelCheckFor423:
    cmpwi r0, 422
    beq _afterCheckFor423

    cmpwi r0, 423
    beq _afterCheckFor423

    b afterCheckFor423

_afterCheckFor423:
    li r3, 1
    b afterCheckFor423
