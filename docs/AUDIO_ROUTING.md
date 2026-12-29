# X32 audio routing and verification

## Status: unverified

The intended source is the X32 **Monitor L/R** signal. A current routing
candidate is `Routing → Card Out → Aux 1-6/Mon`; the expected mapping is that
Monitor L/R may appear on X-USB card channels 7 and 8. **Neither the source
assignment nor the card-channel/ASIO-channel mapping has been verified on the
physical console and driver.** Treat every channel number below as a hypothesis
until measured.

Do not infer the mapping from the menu label alone. Do not change an existing
console routing configuration until all current Card Out assignments and their
uses have been reviewed with the operator.

## Facts versus assumptions

### Partial evidence from supplied screenshot (2026-12-29)

- The screenshot shows the `Card Outs` page with all four output groups.
- In `Out 1-8`, the selected green source is `AuxIn 1-6/TB`.
- In `Out 9-16`, the selected source is `Local 9-16`.
- In `Out 17-24`, the selected source is `Local 17-24`.
- In `Out 25-32`, the selected source is `Local 25-32`.

This confirms only the visible screen state in the supplied image. It does not
show `Aux out 1-6/Mon` selected and does not verify which card channels carry
Monitor L/R or how X-USB ASIO channel numbering corresponds to card outputs.
The existing `Out 1-8` selection must not be changed for X32 Bridge without
operator approval, a review of its current consumers, and a restore plan.

### Supplied setup facts (not independently hardware-tested)

- The console is a Behringer X32 with an X-USB expansion card.
- It is connected to the router over LAN.
- Mixing Station controls the console.
- The desired source is the console's existing Monitor L/R output.

### Unverified assumptions

- `Routing → Card Out → Aux 1-6/Mon` is available and supplies the desired
  Monitor L/R signal in the expected order.
- Monitor L/R occupies card output channels 7 and 8.
- X-USB exposes those card outputs as ASIO input channels 7 and 8 with matching
  numbering and stereo order.
- The installed driver exposes the necessary channel count, sample rate, and
  sample type.
- Assigning Card Out in this way will not alter existing USB recording,
  playback, or other routing.

## Safe verification procedure

1. **Coordinate and inventory.** Obtain permission from the console operator.
   Record the X32 firmware, X-USB card/driver version, current routing pages,
   Card Out source blocks, sample rate/clocking, and any active USB recording,
   playback, or other card use. Save/export or photograph the current routing
   state before any proposed change.
2. **Inspect before changing.** On the console or its supported editor, inspect
   `Routing → Card Out` and identify the source assigned to every card-output
   block. Determine whether the candidate `Aux 1-6/Mon` block is already
   selected and what the corresponding card channels currently feed.
3. **Confirm a safe test window.** If the candidate is not already configured,
   do not change it during a live session or without explicit operator
   approval. Establish how to restore the exact saved routing before making
   any test change. Avoid disrupting existing recordings or USB playback.
4. **Enumerate ASIO inputs.** On the intended Windows PC, install/use the
   vendor's X-USB ASIO driver and inspect the driver/device's reported input
   channels and supported formats. Record the exact driver name/version,
   channel labels/count, sample rate, sample type, and available buffer sizes.
   Do not assume ASIO indices equal X32 card-output indices.
5. **Trace channels independently.** With an approved routing state and a
   known, safe test signal already present in Monitor L/R, inspect every
   candidate ASIO input using a meter or non-disruptive capture tool. Change
   SOLO selection in Mixing Station and confirm which two inputs follow the
   X32 Monitor L/R. Verify left/right order and that unrelated channels do not
   masquerade as the source. Do not insert a test tone into a live PA or alter
   gain/routing without operator authorization.
6. **Cross-check silence and transitions.** Confirm the candidate pair is
   quiet when the monitor signal is quiet and follows at least two different
   SOLO selections. Check for clipping, unexpected level changes, and
   unintended program/audio content.
7. **Restore or approve routing.** Restore the saved routing unless the
   operator explicitly approves retaining the new configuration. Confirm that
   existing recording/playback and card users still work.
8. **Record evidence.** Update this document and `DEVELOPMENT_STATUS.md` with
   console/firmware/card/driver details, Card Out source, exact card and ASIO
   channel mapping, test method, result, routing changes, and any remaining
   uncertainty. Only then may implementation label the pair as verified.

## Information required before implementation

Record at minimum:

| Item | Value / evidence |
| --- | --- |
| X32 model/firmware and X-USB identification | Not yet recorded |
| Windows X-USB ASIO driver name/version | Not yet recorded |
| X32 sample rate and clock state | Not yet recorded |
| Visible Out 1-8 source before testing | AuxIn 1-6/TB — supplied screenshot |
| Other visible Card Out source groups | Out 9-16: Local 9-16; Out 17-24: Local 17-24; Out 25-32: Local 25-32 — supplied screenshot |
| Existing Card Out consumers / effect of changes | Not yet recorded |
| Monitor L/R Card Out source selection | Not yet verified |
| Card channel numbers carrying Monitor L/R | Not yet verified |
| ASIO input indices corresponding to those channels | Not yet verified |
| Left/right order and observed SOLO-follow behavior | Not yet verified |
| Driver input count, formats, rates, and buffer sizes | Not yet verified |
| Restoration / impact on existing USB routes | Not yet verified |

No implementation should hard-code channels 7-8 until this evidence is complete.
