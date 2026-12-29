# Link Club experiment

Only a source build on this branch includes the prototype. The installer and dist folder intentionally stay on preview.5.

Use expendable profiles and save in game first. Keep matching recovery backups for both players. While in Victory Road, hold both until the bar fills and release. Choose Link Club. L hosts and R joins. Compare the six digits in person. L cancels and R confirms. The session uses a separate ESP-NOW identifier and temporary keys. It requires no access point. Choose the same mode inside the game's Cable Club. Return to the overlay to disconnect. The game decides trade evolution and battle rules. There is no separate Safari Zone radio exchange.

The native transfer clock and the pairing roles are independent. At each internal clock transfer the firmware waits for the peer to arm an external clock byte. Requests repeat after 8 ms. The receiver caches its most recent response to avoid advancing twice. The wait fails after 1.8 seconds. A missed heartbeat expires after 30 seconds. Discovery expires after 45 seconds. Pausing at menus can stall a peer. A session failure does not guarantee atomic rollback across two devices. Never use valuable partners for this experiment.

Run on macOS or Linux with a C compiler.

    cc -O2 -fsanitize=address,undefined link_probe.c -o /tmp/linktest
    /tmp/linktest

The test uses two processes, two synthetic CPU instances and local datagrams. It exercises the byte protocol and simulated packet trouble. It bypasses the radio, pairing UI and game code. It does not prove native lobby negotiation, turn completion, trade persistence, disconnection recovery or radio performance.

Hardware acceptance still needs two units. Check cancellation, mismatched codes, matching codes, a full battle, a disposable trade, saving and reloading both parties, a dropped peer before confirmation and a subsequent Field Walk session. A trainer may use Partner Station for individual training in the released build.
