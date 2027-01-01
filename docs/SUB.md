# A subwoofer on the sub feed

One receiver board can drive a subwoofer of your own choice, for example a second sub at the other end of the room. Parts, wiring and flashing are the same as for any other feed: see the [README](../README.md) and [HARDWARE.md](HARDWARE.md).

The `sub` feed is what the soundbar sends to its own wireless sub: the LFE channel plus the bass of every other channel, already filtered near 140 to 145 Hz ([PROTOCOL.md](PROTOCOL.md)). The board only listens, so the soundbar's own sub keeps playing and nothing has to be paired.

## What to connect

A PCM5102A DAC board into the LFE input of an active subwoofer, or of a plate amplifier with a passive one. The feed is mono, so the left or the right output will do.

## Filtering

The soundbar low-passes the feed, with the crossover near 140 to 145 Hz. Below that the feed has a bass boost of about 11 dB, peaking near 41 Hz. Under 30 Hz it falls again but does not stop.

![The subwoofer feed over frequency: a bass boost of about 11 dB near 41 Hz, falling again under 30 Hz, and a low-pass that crosses over to the rear speakers near 140 to 145 Hz](img/sub-feed-response.svg)

### Low cut

In the setup tool, `b` opens the Subwoofer dialog, which sets the low cut, the room EQ and the volume follow in one go (the key is not in the footer, `?` lists it). A ported subwoofer can flap its port on scenes below its tuning: the DALI SUB E-12 F did below about 25 Hz. If the subwoofer or plate amplifier has its own subsonic or low-cut filter, turn that on. If not, use the board's: `l` in the tool steps it through off, 20, 25, 28, 30 and 35 Hz, or type `i2s hpf 25` on the console for a 4th-order high-pass at 25 Hz. Start at 25 Hz. `s` in the tool or `store` on the console keeps it.

### Room EQ

A room mode is one note that booms on every scene and rings on. A cut of a few dB at that note does more than any level setting. Find the note by ear, with bass test tones at your seat; in one room it was 44 Hz. If the subwoofer has its own EQ, make the cut there. If not, use the board's: the dialog or `i2s peq 44 -6 60` on the console sets the note, the depth and the width (44 Hz, -6 dB, Q 6), and `e` in the tool steps the depth through off, -3, -6, -9 and -12 dB. `s` or `store` keeps it. Both filters are off by default and apply to whatever the board plays. They cost the board decode time: with both on, about four frames in ten play with 8 bits instead of 12, which a subwoofer does not show.

## Subwoofers that work

Reported in use on the sub feed. Add yours with a pull request.

| Subwoofer | Input | Output board | Notes |
|---|---|---|---|
| DALI SUB E-12 F | LFE | PCM5102A DAC board | active, ported, in daily use on an HW-Q995H; wants a low cut near 25 Hz |

## Set up

1. Flash the board ([README](../README.md#build-and-flash), "Build and flash") and turn the subwoofer's own level down.
2. Play something with bass on the TV and run `./tools/open_ensemble_tool.py`.
3. Pick **Subwoofer** in the Feed list and press Enter.
4. Press `f` and wait for `Link: GOOD`, then `s` (store) and `a` (autoplay).

The board now plays the sub feed at every power-up. The keys are in [tools/README.md](../tools/README.md), the console commands in [CODE.md](CODE.md), section 7.

## Set the level once

The board follows the soundbar's volume, and adds the Woofer level from the remote:

| Soundbar volume | Board output |
|---|---|
| 10 and below | 20 dB down |
| 25 | about 10 dB down |
| 100 | full level |

The soundbar sends these levels only when they change. A freshly flashed board stays 20 dB down until you press volume at 10 or above, and takes the Woofer level as 0 dB until you change it once. Both messages stop when the soundbar's own sub is disconnected, so keep that sub powered.

1. Set your normal listening volume, then press volume up and down once.
2. Open the subwoofer's crossover fully, or use its LFE input. The feed is already filtered.
3. Turn up the subwoofer or plate amplifier until the bass fits. Leave it there and use the remote from now on.
4. Try both positions of the phase switch and keep the one with the fuller bass at your seat.

`w` in the tool changes what the board follows, and `s` stores the choice:

| Mode | The board follows | Console |
|---|---|---|
| Volume and Woofer (default) | the volume and the Woofer level | `i2s follow on`, `i2s follow sub on` |
| Volume only | the volume | `i2s follow on`, `i2s follow sub off` |
| Off | nothing | `i2s follow off` |

Turn the subwoofer down before you turn the follow off: the output can jump up by 20 dB. With the follow off, keep `i2s gain` at 0 dB or below.

## Troubleshooting

For the board and the reception, see the [README](../README.md#troubleshooting) and [DIAGNOSIS.md](DIAGNOSIS.md).

| Symptom | Likely cause | Do this |
|---|---|---|
| Much too quiet | no volume message yet, still 20 dB down | Press volume up once, at 10 or above |
| `Link: GOOD` but no bass | no bass in the scene, or the DAC output is off | Play something with bass and press `p` to hear the feed on the PC; if it is there, check the DAC |
| The remote does not change the level | the follow is off, or the soundbar's own sub is disconnected | Press `w` until it shows volume and Woofer; power the soundbar's sub |
| A steady hum | possibly a ground loop between the USB supply and the amplifier | Check the supply and the audio cable |
| The port chuffs or flaps on loud scenes | content below the subwoofer's tuning | Turn on the low cut (`l`, or `i2s hpf 25`) |
