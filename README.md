# Hyper Street Fighter Alpha: a native PC port

The PS2 game *Street Fighter Alpha Anthology*'s Hyper Street Fighter Alpha, rebuilt as a natively
compiled PC game: it runs without an emulator, plays with a pad, and produces the game's own music
and sound effects.

## What is here

This page describes the port and how it is built. It holds no source code and no game data: the
game's data must come from your own copy of the disc (the PS2 *Street Fighter Alpha Anthology*,
USA version), as the build tools require.

The port is built from the public [cps2recomp](https://github.com/tmcleroy/cps2recomp) project, with
the HSFA game added to it, and it recompiles the 68000 program that
[Rickow's HSFA](https://github.com/Rickow/HSFA) builds from the disc. Neither of those two, nor this
repo's source, is in this repository.

## Status (2026-12-17)

The game plays offline on Windows and Linux (via the
[Soggy Pigeon](https://github.com/BrendleFly/Soggy-Pigeon) app, which finds and launches it), and
the scripted sweeps are all against the arcade board's own behaviour, checked frame by frame with a
cycle-exact emulator of the same board (FBNeo's core) on our own data:

- Training mode plays with a pad: sound effects, a full match, characters drawn correctly. The
  dragon-punch freeze is fixed (the port's widescreen rewrites are gone: one of them returned inside
  the airborne fighter's handler before its physics ran; the original game is not widescreen, and
  the game now plays in the board's own 384 columns throughout).
- All three dragon punch versions verified by play.
- VERSUS 2P and VERSUS 1P, each through select, version, mode selection, handicap, the match itself
  (KO, ROUND 2, FINISH/PERFECT) and back to select.
- Eight other character matchups draw the same characters and the same stages.
- MENU EXIT closes the port now: on the PS2 the item asked the portage's engine to take the game
  back to the Anthology's menu of games, and here nothing answers that asking, so the asking is the
  port's own quit. (OPTION asks the engine for its screen the same way and still just returns to
  the menu, as it always did here.)
- The pictures are the reference core's: 0.00% of pixels on the comparisons that were run.
- The music handoff out of the character select is fixed. The game starts the stage tune and
  fades the select tune together, at "FIGHT!" — in a training session some 11 seconds after the
  match was made — so the select tune played on into the match. Now the stage tune starts the
  moment the match is made (the versus card coming up), chosen by the game's own rule (one
  player's theme; the coin between the two players in VERSUS and TRAINING is thrown then), the
  select tune fades out over two seconds, and every music fade lasts two seconds at most.
- Rollback integrity is proven offline: a run with late, guessed inputs hashes frame-for-frame
  identical to a run with all inputs on time, and deterministic states round-trip bit-for-bit.

Still not done: the in-game menu's extra features, some of the cast, the music check by ear, and
online play (the rollback state hooks for the Soggy Pigeon app are in progress). The characters of
the first and second games have their sounds replayed on a second sound chip; they are wired and
verified in the engine, and listening for them is the last sound to check.

## Legal note

No game code, art, music or data from the original disc is here, and none is added by this page.
To build or use the port you must own the original disc and extract the data from it yourself.
