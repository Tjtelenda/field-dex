# Voice Lab

**From National Dex on Home, tap L twice, then R to open Voice Lab.** It is also in the Home Menu under double R. Training is optional and offline. The sprite and name identify the exact species before the mic turns on.

| Option | How to use it |
|---|---|
| Train this name | Starts with the last Dex entry. After a wrong match, look up the right species manually, hold both buttons for Home and use this option. |
| Browse species | L moves forward, two taps move forward twice and holding L scrolls. R selects. |
| Dex number | Enter four digits including leading zeroes. L changes the digit, R accepts. Try 0025, 0052 and 0094. |
| Guided training | Starts at the lowest untrained number. L skips without saving, R chooses. After saving, R offers the next untrained name. |
| Saved names | Browse saved names. Tap R to review, then R again to delete or L to cancel. Train the same species again to replace it. |
| Mic check | Hold R and speak normally. Release for a signal-level estimate. Nothing is saved. |
| Back | Return to your starting menu. |

## Teaching a name

1. Check the sprite and name. Hold R until the animated meter appears. Say **just the name** naturally and release. Leave a little quiet at both ends. Keep each take under 2.5 seconds.
2. Wait for the next bar. Repeat twice for three accepted samples. If asked to retry, stay on the same name. L cancels while collecting samples.
3. Check the name again. R saves all three. L discards all three and starts over. Double R returns to the menu. Replacement requires confirmation and keeps the old patterns until saved.
4. Return Home by holding both buttons for 1.1 seconds. Set the correct generation, then hold R and ask for the name normally. A Pokémon name and a question about that Pokémon are different commands. Personal training is for the name alone. It does not teach questions, guide phrases or type names.

The local matcher compares three patterns alongside the built-in templates. It can still offer up to three suggestions or ask you to try again. No background listening, cloud processing or automatic learning occurs.

## Storage

Three 360-byte fingerprints per species use 1,107,000 bytes at full enrollment. The reservation occupies 343 × 4,096 bytes at absolute 0x220000–0x376FFF in the unused tail of the graphics slot. 342 data sectors share one recovery sector. Never erase this range as part of a graphics refresh. An older app may ignore it. A backup of the ordinary profile alone does not include it.

No raw audio is saved. Fingerprints remain personal data in local flash and are not encrypted. Delete individual names through Saved names or clear them with the full Erase and reset operation. Do not share raw device dumps. The firmware package contains no personal patterns.

![Voice Lab screens rendered in the host simulator](Voice-Lab.png)
