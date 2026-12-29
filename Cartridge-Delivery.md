# Cartridge delivery · experimental desktop companion

For an original English Game Boy Red, Blue or Yellow cartridge with working battery-backed SRAM, a stable reader supported by [FlashGBX](https://github.com/lesserkuma/FlashGBX), Python 3.9+ and a desktop FlashGBX CLI on your PATH. No reader software is bundled or installed by the wizard. A browser cannot launch the native reader. This has passed simulated tests only. Use a spare cartridge first.

1. Make your own independent backup of the cartridge save with FlashGBX. Check that the game loads, there is an empty party slot and the reader is in its Game Boy configuration. Avoid reproduction carts, batteryless conversions and unreliable batteries. Close other programs using the reader.
2. Use the manager's Move Pokémon out on an AIPI party slot. This removes the partner from the AIPI before delivery. Keep the exported .pk1 and recovery file private. If delivery fails the .pk1 stays on disk. There is no reverse import.
3. From the extracted installer folder, preview with the reader port, a .pk1 and a **new** local folder. In a source checkout run from wizard/. Substitute your own port and filenames.

        python3 cartridge.py partner.pk1 preview --port /dev/cu.READER

   On Windows use, for example, `py cartridge.py partner.pk1 preview --port COM5`. The reader port belongs to the USB cartridge adapter, never the AIPI. The tool temporarily reads the ROM to verify the edition and species order, checks two matching 32 KiB save reads and writes original.sav, proposed.sav and checks.txt locally. Compare the proposed party in a save viewer before proceeding.
4. For actual delivery run again with a different folder and --write.

        python3 cartridge.py partner.pk1 delivery --port /dev/cu.READER --write

   Check edition, species number, level and party position. Type WRITE only if correct. The tool checks the cartridge and save again. FlashGBX also requests confirmation. Keep the cartridge seated and power stable. FlashGBX writes the entire save RAM. The program checks two independent readbacks against the proposal. It never requests a ROM write.
5. After verification, disconnect according to the reader manual and inspect the party on your Game Boy. Don't reuse the file. Duplicate checking covers the current party only. No legality, cross-device uniqueness or trading-evolution guarantee.

If anything fails after writing, stop. Keep both backups. Recheck the cartridge identity and battery. Use FlashGBX Restore Save with original.sav for that exact cartridge, then back up again and compare SHA-256 with the original before playing. Restoring loses later progress. Do not automatically retry on an unstable connection.

Only the new party slot, list terminator, count, seen and owned bits and main checksum change. No PC box writes. No DS or 3DS wireless transfer.
