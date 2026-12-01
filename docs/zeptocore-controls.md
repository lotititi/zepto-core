# Zeptocore knob controls

These are the mappings in the current firmware source. Knobs **1, 2, 3** are
labelled **X, Y, Z**, respectively. Hold the modifier button while turning a knob.

| Combination | Function | Behavior |
| --- | --- | --- |
| **A + 1 (X)** | Output volume | Turn up to increase volume. |
| **A + 2 (Y)** | Low-pass filter cutoff | Turn up to open the filter. |
| **A + 3 (Z)** | Realtime time stretching | About 1×–16×, with finer adjustment at the low end; bypassed below roughly 1.1×. |
| **B + 1 (X)** | Random slice jump probability | Adjusts how often the playback jumps to a random slice. |
| **B + 2 (Y)** | Pitch / playback rate | Lower to higher, with a neutral zone around the center. |
| **B + 3 (Z)** | Tempo | Approximately half to 1½ times the source BPM, limited to 30–300 BPM. |
| **D + 1 (X)** | Sample selection | Selects a sample from the current sample-selection list. |
| **C + 1 (X)** | Random Tunnel | Adjusts how often playback temporarily switches to another sample. |
| **C + 2 (Y)** | Random slice sequence | Low end disables it; middle range selects sequence length; upper end regenerates an 8-step sequence and enables phrase-end retriggering. |
| **D + 2 (Y)** | Sequencer quantization | Sets how closely sequence timing is snapped to the grid. |
| **C + 3 (Z)** | Grimoire Break probability | Controls how likely the Break function is to trigger the selected rune's effects. |
| **D + 3 (Z)** | Grimoire rune | Selects which set of effects the Break function may trigger. |

Random Tunnel (C+X) uses a short 64-frame edge fade at sample changes to reduce
clicks while preserving most of each sample's attack.

Time Stretch now uses live grains from the selected normal-speed audio. The
triggered effect applies 8× stretch; when the continuous control is also active,
the larger amount wins, up to 16×. Clearing the effect restores the continuous
setting without changing files or restarting playback. Old companion WAVs are
unused and can remain on the card.

The A/B remap moves volume from A+3 to A+1, filter from B+2 to A+2,
realtime stretch from B+3 to A+3, playback rate from A+2 to B+2, and tempo
from A+1 to B+3. The B+1 and D+1 assignments are listed above. The remap
applies with or without the optional visualizer firmware flag.

Other C/D combinations, unmodified knob behavior, and Mash-mode held-effect
parameter editing are unchanged. The standard Zeptocore build uses
`DJ_FILTER=0`, so A+2 is low-pass only; custom `DJ_FILTER=1` builds retain the
existing DJ filter sweep on that same new combination.

In Jump mode, a two-pad retrigger combo starts on the next 1/16-note boundary,
using the current BPM transport. Its existing repeat-rate and retrigger behavior
continue from that aligned start. The random duration is retained as the anchor;
the retrigger ends at the nearest 1/16-note boundary (every second boundary is
also an 1/8 note), without ending before its final retrigger pulse. Holding the
first pad in the combo keeps the retrigger repeating beyond that duration;
releasing it ends the retrigger on the next 1/16-note boundary.

In Jump mode, holding one slice pad starts repeating that slice on the selected
straight grid, initially 1/8 note. Turn Z to select 1/8, 1/16, 1/32, or 1/64
note. While the pad is held, X temporarily controls pitch and Y temporarily
controls the filter. Releasing the pad stops repetition and restores the pitch
and filter settings from before the hold. Z returns to its normal mapping when
no slice pad is held.

## MIDI and feedback

The outgoing MIDI CC moves with the function. CC numbers, incoming CC behavior,
parameter ranges, and LED feedback patterns are unchanged:

| Combination | MIDI CC | Function |
| --- | --- | --- |
| A+1 | 7 | Volume |
| A+2 | 19 | Filter |
| A+3 | 20 | Realtime stretch |
| B+1 | 24 | Random slice jump probability |
| B+2 | 16 | Pitch / playback rate |
| B+3 | 15 | Tempo |
| D+1 | 21 | Sample selection |
| C+1 | 22 | Random Tunnel |
| C+2 | 18 | Random sequence |
| D+2 | 23 | Sequencer quantization |
| C+3 | 25 | Grimoire Break probability |
| D+3 | 26 | Grimoire rune |

Implementation: [`lib/zeptocore.h`](../lib/zeptocore.h).
Build with `make zeptocore`, or build without flashing with
`make zeptocore ZEPTOCORE_VISUALIZER=ON` for visualizer telemetry.
Older installed firmware retains its old mappings until updated.
