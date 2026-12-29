# X32 audio routing and verification

## Status: source selection identified; channel mapping unverified

The intended source is the X32 **Monitor L/R** signal. A current routing
selection is reported as `Routing → Card Out → Aux out 1-6/Mon` for outputs
1-8. The expected mapping is that Monitor L/R may appear on X-USB card channels
7 and 8. **The selected source is identified, but the card-channel/ASIO-channel
mapping and actual signal behavior have not been verified on the physical
console and driver.** Treat every channel number below as a hypothesis until
measured.

Do not infer the mapping from the menu label alone. Do not change an existing
console routing configuration until all current Card Out assignments and their
uses have been reviewed with the operator.

## Facts versus assumptions

### Partial evidence from supplied screenshot (2026-12-29)

- The screenshot shows the `Card Outs` page with all four output groups.
- The user clarified that in `Out 1-8`, the selected green source is the top
  `Aux out 1-6/Mon` option (not `AuxIn 1-6/TB`).
- In `Out 9-16`, the selected source is `Local 9-16`.
- In `Out 17-24`, the selected source is `Local 17-24`.
- In `Out 25-32`, the selected source is `Local 25-32`.

The user's clarification identifies the selected source for `Out 1-8` as
`Aux out 1-6/Mon`. This confirms the configured source assignment, but does not
verify which card channels within that block carry Monitor L/R, the left/right
order, or how X-USB ASIO channel numbering corresponds to card outputs. Do not
change this or any other existing Card Out assignment during verification.

### Supplied setup facts (not independently hardware-tested)

- The console is a Behringer X32 with an X-USB expansion card.
- It is connected to the router over LAN.
- Mixing Station controls the console.
- The desired source is the console's existing Monitor L/R output.

### Unverified assumptions

- The selected `Aux out 1-6/Mon` source supplies the desired Monitor L/R signal
  in the expected card-channel order.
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
2. **Inspect without changing.** On the console or its supported editor,
   confirm `Routing → Card Out` still shows `Aux out 1-6/Mon` for `Out 1-8`.
   Identify other card-output assignments and consumers; do not modify any
   existing assignment for this verification.
3. **Confirm a safe test window.** If the candidate is not already configured,
   do not change it during a live session or without explicit operator
   approval. Establish how to restore the exact saved routing before making
   any test change. Avoid disrupting existing recordings or USB playback.
4. **Enumerate ASIO inputs.** On the intended Windows PC, install/use the
   vendor's X-USB ASIO driver and inspect the driver/device's reported input
   channels and supported formats. Record the exact driver name/version,
   channel labels/count, sample rate, sample type, and available buffer sizes.
   Do not assume ASIO indices equal X32 card-output indices.
5. **Identify the intended pair.** With the existing routing unchanged and a
   known, safe signal present in Monitor L/R, inspect the available ASIO inputs
   using a meter or non-disruptive capture tool. Identify the two inputs that
   carry the desired stereo signal and verify left/right order. Assign those
   inputs in X32 Bridge; stop the stream before changing the selected pair.
   Do not assume adjacent input indices form a stereo pair.
6. **Cross-check the selection.** Confirm the selected pair carries the
   intended signal, has the expected left/right order, and does not clip or
   include unintended audio. The X32 Bridge pair remains fixed while playing;
   any console changes to the signal are handled by the X32, not by pair
   switching in the application. Do not insert a test tone into a live PA or
   alter gain/routing without operator authorization.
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
| Visible Out 1-8 source before testing | Aux out 1-6/Mon — screenshot and user clarification |
| Other visible Card Out source groups | Out 9-16: Local 9-16; Out 17-24: Local 17-24; Out 25-32: Local 25-32 — supplied screenshot |
| Existing Card Out consumers / effect of changes | Not yet recorded |
| Monitor L/R Card Out source selection | Not yet verified |
| Card channel numbers carrying Monitor L/R | Not yet verified |
| ASIO input indices corresponding to those channels | Not yet verified |
| Left/right order of selected ASIO pair | Not yet verified |
| Driver input count, formats, rates, and buffer sizes | Not yet verified |
| Restoration / impact on existing USB routes | Not yet verified |

No implementation should hard-code channels 7-8 until this evidence is complete.
